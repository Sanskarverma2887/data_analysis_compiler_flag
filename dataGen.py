import os
import time
import subprocess
import lizard
import re
import pandas as pd
import sys

# --- CONFIGURATION ---
SOURCE_DIR = "."  # Current directory
OUTPUT_CSV = "compiler_dataset.csv"
COMPILER = "gcc"
FLAGS = ["-O2", "-O3", "-Os", "-Ofast"]
ITERATIONS = 5    # Run 5 times to average out noise 

# --- FEATURE EXTRACTOR ---
def extract_features(filepath):
    """
    Extracts static features from C source code.
    Includes: CCN, Tokens, Params, Nesting, and Density metrics.
    """
    try:
        with open(filepath, 'r', errors='ignore') as f:
            code = f.read()
    except Exception as e:
        print(f"Error reading {filepath}: {e}")
        return None

    # 1. Lizard Analysis (Complexity & Structure)
    analysis = lizard.analyze_file(filepath)
    
    total_ccn = 0
    total_tokens = 0
    total_params = 0
    max_nesting = 0
    func_count = len(analysis.function_list)

    if func_count > 0:
        for func in analysis.function_list:
            total_ccn += func.cyclomatic_complexity
            total_tokens += func.token_count
            total_params += len(func.parameters)
            # Check nesting from library
            if func.top_nesting_level > max_nesting:
                max_nesting = func.top_nesting_level

        avg_ccn = total_ccn / func_count
        avg_tokens = total_tokens / func_count
        avg_params = total_params / func_count
    else:
        avg_ccn = 0
        avg_tokens = 0
        avg_params = 0

    # Fallback: Manual Nesting Check if library returns 0
    if max_nesting == 0 and "{" in code:
        current_depth = 0
        for char in code:
            if char == '{':
                current_depth += 1
                if current_depth > max_nesting: max_nesting = current_depth
            elif char == '}':
                current_depth -= 1

    # 2. Regex Analysis (Token Density)
    loc = len(code.splitlines())
    if loc == 0: loc = 1
    
    # Keyword Counts
    loops = len(re.findall(r'\b(for|while|do)\b', code))
    floats = len(re.findall(r'\b(float|double)\b', code))
    ifs = len(re.findall(r'\b(if|else|switch)\b', code))
    pointers = len(re.findall(r'\*|\->', code))
    math_ops = len(re.findall(r'\+|\-|\*|\/|%', code))
    bitwise_ops = len(re.findall(r'\&|\||\^|<<|>>', code))
    
    return {
        "Filename": os.path.basename(filepath),
        "LOC": loc,
        "Avg_CCN": round(avg_ccn, 2),
        "Avg_Tokens": round(avg_tokens, 2),
        "Avg_Params": round(avg_params, 2),
        "Max_Nesting": max_nesting,
        "Loop_Density": round(loops / loc, 4),
        "Float_Density": round(floats / loc, 4),
        "Branch_Density": round(ifs / loc, 4),
        "Pointer_Density": round(pointers / loc, 4),
        "Math_Density": round(math_ops / loc, 4),
        "Bitwise_Density": round(bitwise_ops / loc, 4)
    }

# --- PERFORMANCE MEASUREMENT (The Oracle) ---
def measure_performance(filepath):
    """
    Compiles and runs the file with all flags to find the winner.
    """
    base_name = os.path.splitext(filepath)[0]
    results = {}
    
    print(f"Processing {base_name}...")

    for flag in FLAGS:
        output_bin = f"{base_name}_bench.exe"
        
        # 1. Compile
        # We use -lm for math libraries
        compile_cmd = [COMPILER, filepath, flag, "-o", output_bin, "-lm"]
        try:
            subprocess.run(compile_cmd, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        except subprocess.CalledProcessError:
            print(f"  > Compilation failed for {flag}. Skipping.")
            results[flag] = float('inf')
            continue

        # 2. Run and Time
        avg_time = 0
        valid_runs = 0
        
        for _ in range(ITERATIONS):
            start = time.time()
            try:
                # Timeout is crucial for infinite loops or very slow code
                subprocess.run([f"./{output_bin}"], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=5.0)
                end = time.time()
                avg_time += (end - start)
                valid_runs += 1
            except subprocess.TimeoutExpired:
                # If it takes > 5s, it's definitely not the optimal flag compared to others taking 0.001s
                avg_time += 10.0 
            except Exception:
                avg_time += 10.0

        # Calculate average
        if valid_runs > 0:
            results[flag] = avg_time / ITERATIONS
        else:
            results[flag] = float('inf')

        # Cleanup binary
        if os.path.exists(output_bin):
            os.remove(output_bin)

    # 3. Determine Winner
    valid_results = {k: v for k, v in results.items() if v != float('inf')}
    
    if not valid_results:
        print(f"  > Failed to get any valid timings.")
        return "ERROR"
    
    # Get flag with minimum execution time
    best_flag = min(valid_results, key=valid_results.get)
    print(f"  > Winner: \033[92m{best_flag}\033[0m ({valid_results[best_flag]:.6f}s)")
    
    return best_flag

# --- MAIN EXECUTION ---
def main():
    data = []
    
    # Automatically find ALL .c files in the current folder
    c_files = [f for f in os.listdir(SOURCE_DIR) if f.endswith('.c')]
    
    if not c_files:
        print("No .c files found! Make sure you are in the correct directory.")
        return

    print(f"Found {len(c_files)} C files. Starting ground truth generation...")
    print("-" * 60)

    for c_file in c_files:
        # 1. Extract Features
        features = extract_features(c_file)
        if features is None: continue
        
        # 2. Get Ground Truth Label
        best_flag = measure_performance(c_file)
        
        # 3. Save Valid Data
        if best_flag != "ERROR":
            features["Label"] = best_flag
            data.append(features)

    # 4. Export to CSV
    if data:
        df = pd.DataFrame(data)
        # Ensure Label is the last column
        cols = [c for c in df.columns if c != "Label"] + ["Label"]
        df = df[cols]
        
        df.to_csv(OUTPUT_CSV, index=False)
        print("-" * 60)
        print(f"Success! Dataset saved to '{OUTPUT_CSV}' with {len(df)} rows.")
        print("You can now run 'train_model.py'.")
    else:
        print("No valid data generated.")

if __name__ == "__main__":
    main()
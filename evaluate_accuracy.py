import pandas as pd
import joblib
import xgboost as xgb
import os
import re
import lizard
import sys

# --- CONFIGURATION ---
DATASET_FILE = "compiler_dataset.csv"
MODEL_FILE = "compiler_optimizer.model"
ENCODER_FILE = "label_encoder.pkl"

def extract_features_fresh(filepath):
    """
    Re-runs feature extraction on the file to ensure the tool 
    works end-to-end, rather than just reusing CSV data.
    """
    try:
        with open(filepath, 'r', errors='ignore') as f:
            code = f.read()
    except FileNotFoundError:
        return None

    # 1. Lizard Analysis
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
            if func.top_nesting_level > max_nesting:
                max_nesting = func.top_nesting_level

        avg_ccn = total_ccn / func_count
        avg_tokens = total_tokens / func_count
        avg_params = total_params / func_count
    else:
        avg_ccn = 0
        avg_tokens = 0
        avg_params = 0
        
    if max_nesting == 0 and "{" in code:
        current_depth = 0
        for char in code:
            if char == '{':
                current_depth += 1
                if current_depth > max_nesting: max_nesting = current_depth
            elif char == '}':
                current_depth -= 1

    # 2. Regex Analysis
    loc = len(code.splitlines())
    if loc == 0: loc = 1
    
    loops = len(re.findall(r'\b(for|while|do)\b', code))
    floats = len(re.findall(r'\b(float|double)\b', code))
    ifs = len(re.findall(r'\b(if|else|switch)\b', code))
    pointers = len(re.findall(r'\*|\->', code))
    math_ops = len(re.findall(r'\+|\-|\*|\/|%', code))
    bitwise_ops = len(re.findall(r'\&|\||\^|<<|>>', code))

    features = {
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
    
    return pd.DataFrame([features])

def evaluate_system():
    # 1. Load Resources
    if not os.path.exists(DATASET_FILE):
        print("Error: Dataset CSV not found.")
        return
    
    print(f"Loading Ground Truth from {DATASET_FILE}...")
    df = pd.read_csv(DATASET_FILE)
    
    print("Loading AI Model...")
    model = xgb.XGBClassifier()
    model.load_model(MODEL_FILE)
    le = joblib.load(ENCODER_FILE)
    
    correct_count = 0
    total_count = 0
    
    print("-" * 85)
    print(f"{'Filename':<20} | {'Predicted':<10} | {'Actual':<10} | {'Result':<10}")
    print("-" * 85)

    # 2. Iterate through every file in the dataset
    for index, row in df.iterrows():
        filename = row['Filename']
        actual_label = row['Label']
        
        # Run the Prediction (End-to-End Test)
        features = extract_features_fresh(filename)
        
        if features is None:
            print(f"{filename:<20} | {'ERROR':<10} | {actual_label:<10} | ❌ File Missing")
            continue
            
        prediction_idx = model.predict(features)[0]
        predicted_label = le.inverse_transform([prediction_idx])[0]
        
        # Compare
        is_correct = (predicted_label == actual_label)
        result_icon = "✅ PASS" if is_correct else "❌ FAIL"
        
        if is_correct:
            correct_count += 1
        
        print(f"{filename:<20} | {predicted_label:<10} | {actual_label:<10} | {result_icon}")
        total_count += 1

    # 3. Final Report
    print("-" * 85)
    if total_count > 0:
        accuracy = (correct_count / total_count) * 100
        print(f"Final Accuracy: {accuracy:.2f}% ({correct_count}/{total_count} correct)")
    else:
        print("No files were processed.")
    print("-" * 85)

if __name__ == "__main__":
    evaluate_system()
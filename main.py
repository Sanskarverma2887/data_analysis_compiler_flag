import sys
import os
import re
import joblib
import pandas as pd
import xgboost as xgb
import lizard
import numpy as np

# --- CONFIGURATION ---
MODEL_FILE = "compiler_optimizer.model"
ENCODER_FILE = "label_encoder.pkl"
DATASET_FILE = "compiler_dataset.csv"  # The file with the correct answers

def extract_features(filepath):
    """ Extracts features from the input C file. """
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
        
    # Fallback for Max Nesting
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

def get_ground_truth(filename):
    """ Looks up the correct flag in the CSV file. """
    if not os.path.exists(DATASET_FILE):
        return "Unknown (CSV missing)"
    
    try:
        df = pd.read_csv(DATASET_FILE)
        # Find the row where 'Filename' matches our input
        row = df[df['Filename'] == filename]
        if not row.empty:
            return row.iloc[0]['Label']
        else:
            return "Unknown (File not in CSV)"
    except Exception as e:
        return f"Error reading CSV: {e}"

def predict_optimization(filepath):
    filename = os.path.basename(filepath)
    
    # 1. Load Model
    if not os.path.exists(MODEL_FILE) or not os.path.exists(ENCODER_FILE):
        print("Error: Model files not found. Run 'train_model.py' first.")
        return

    model = xgb.XGBClassifier()
    model.load_model(MODEL_FILE)
    le = joblib.load(ENCODER_FILE)

    # 2. Extract Features
    print(f"Analyzing {filename}...")
    features_df = extract_features(filepath)
    
    if features_df is None:
        print(f"Error: Could not read file '{filepath}'")
        return

    # 3. Predict
    prediction_idx = model.predict(features_df)[0]
    predicted_flag = le.inverse_transform([prediction_idx])[0]
    
    # 4. Get Actual (Ground Truth) from CSV
    actual_flag = get_ground_truth(filename)

    # 5. Report
    print("-" * 50)
    print(f"File: {filename}")
    print(f"AI Prediction:      {predicted_flag}")
    print(f"Actual Best Flag:   {actual_flag}")
    print("-" * 50)
    
    if actual_flag == predicted_flag:
        print("SUCCESS: Prediction matches")
    elif "Unknown" in actual_flag:
        print("WARNING: Could not verify (File not found in CSV).")
    else:
        print("MISMATCH: The model predicted differently.")
    print("-" * 50)

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python main.py <filename.c>")
    else:
        predict_optimization(sys.argv[1])
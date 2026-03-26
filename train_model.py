import pandas as pd
import xgboost as xgb
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import LabelEncoder
from sklearn.metrics import accuracy_score, classification_report
import joblib
import os
import numpy as np

# --- CONFIGURATION ---
DATA_FILE = "compiler_dataset.csv"
MODEL_FILE = "compiler_optimizer.model"
ENCODER_FILE = "label_encoder.pkl"

def train():
    # 1. Load Data
    print(f"Loading dataset from '{DATA_FILE}'...")
    if not os.path.exists(DATA_FILE):
        print("Error: CSV file not found! Please run your data generation script first.")
        return

    df = pd.read_csv(DATA_FILE)

    # Separate Features (X) and Target (y)
    X = df.drop(columns=["Label", "Filename"]) 
    y = df["Label"]

    print(f"Dataset loaded: {len(df)} rows.")

    # 2. Encode Labels
    le = LabelEncoder()
    y_encoded = le.fit_transform(y)
    
    # Save the encoder
    joblib.dump(le, ENCODER_FILE)
    classes = list(le.classes_)
    print(f"Classes found and encoded: {classes}")

    # 3. Split Data
    # FIX: Removed 'stratify=y_encoded' to allow training on tiny datasets
    X_train, X_test, y_train, y_test = train_test_split(
        X, y_encoded, test_size=0.2, random_state=42
    )

    # 4. Train XGBoost Model
    print("Training XGBoost Classifier...")
    model = xgb.XGBClassifier(
        objective="multi:softmax",
        num_class=len(classes),
        eval_metric="mlogloss"
    )
    
    model.fit(X_train, y_train)

    # 5. Evaluate
    predictions = model.predict(X_test)
    accuracy = accuracy_score(y_test, predictions)
    
    print("-" * 30)
    print(f"Model Accuracy: {accuracy * 100:.2f}%")
    print("-" * 30)
    
    # Handle missing classes in the test set gracefully
    unique_labels = np.unique(np.concatenate((y_test, predictions)))
    target_names = [classes[i] for i in unique_labels]

    print(classification_report(
        y_test, 
        predictions, 
        target_names=target_names, 
        labels=unique_labels,
        zero_division=0
    ))

    # 6. Save Model
    model.save_model(MODEL_FILE)
    print(f"Model saved to '{MODEL_FILE}'")
    print(f"Encoder saved to '{ENCODER_FILE}'")
    print("Training Complete!")

if __name__ == "__main__":
    try:
        train()
    except Exception as e:
        print(f"\nCRITICAL ERROR: {e}")
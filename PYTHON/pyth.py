import pandas as pd
import numpy as np

# Create the DataFrame; NaN represents missing values.
df = pd.DataFrame({
    "PatientID": [1001, 1002, 1003, 1004, 1005],
    "Age": [45, 50, np.nan, 40, 55],
    "Weight": [78, 85, 70, np.nan, 90],
    "BloodPressure": [120, np.nan, 130, 115, 140],
    "Cholesterol": [190, 210, 180, 200, np.nan],
    "Diabetes": ["Yes", "No", "Yes", "No", "Yes"]
})

# i. Summary statistics for numerical columns
print("Summary statistics:")
print(df.select_dtypes(include="number").describe())

# ii. Count patients with and without diabetes
print("\nDiabetes counts:")
print(df["Diabetes"].value_counts())

# iii. Fill missing numerical values with each column's mean
numeric_cols = df.select_dtypes(include="number").columns
df[numeric_cols] = df[numeric_cols].fillna(df[numeric_cols].mean())

print("\nDataFrame after filling missing numerical values with the mean:")
print(df)
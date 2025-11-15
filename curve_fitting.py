import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import curve_fit
from sklearn.metrics import r2_score  # pip install scikit-learn
import pandas as pd
from sklearn.preprocessing import MinMaxScaler

# Define the logistic growth model
def logistic_growth(x, beta, x0):
    return 1 / (1 + np.exp(-beta * (x - x0)))

# Function to compute BIC
def calculate_bic(n, rss, k):
    return n * np.log(rss / n) + k * np.log(n)

print("Please enter the communication range you want to analyze.")
communication_range = int(input("communication_range:"))

# Load the Excel file
df = pd.read_excel("avg.xlsx")

# Extract rows where Communication range is 0 or the selected communication_range
df_sub = df[df["Communication range"].isin([0, communication_range])]

# Separate the data for each range
df_range_0 = df_sub[df_sub["Communication range"] == 0]
df_range_c = df_sub[df_sub["Communication range"] == communication_range]

# Safety check (in case there is no data for the selected range)
if df_range_c.empty:
    raise ValueError(f"No data found for Communication range = {communication_range}")

# Convert columns to lists
x_data_0 = df_range_0["Penetration Rate of Connected Autonomous Vehicles (CAVs)"].tolist()
y_data_0 = df_range_0["Total CO2 Emissions"].tolist()

x_data_c = df_range_c["Penetration Rate of Connected Autonomous Vehicles (CAVs)"].tolist()
y_data_c = df_range_c["Total CO2 Emissions"].tolist()

# ======================================
# Combine x_data_0 with x_data_c
# Combine y_data_0 with y_data_c
# ======================================
x_data = x_data_0 + x_data_c
y_data = y_data_0 + y_data_c

print("Combined x_data:", x_data)
print("Combined y_data:", y_data)

# Convert to NumPy arrays for numerical operations
x_data = np.array(x_data, dtype=float)
y_data = np.array(y_data, dtype=float)

n = len(y_data)  # Number of data points

# Normalize y
y_min=134875.6094
y_max=175556.3906

y_scaled = (y_data - y_min) / (y_max - y_min)

# Display scaled data
df_scaled = pd.DataFrame({
    'y_data': y_data,
    'y_scaled': y_scaled
})

print(df_scaled)

# Curve fitting
# Logistic growth model
initial_guess_logistic = [np.median(x_data), 1]
params_logistic, _ = curve_fit(logistic_growth, x_data, y_scaled, p0=initial_guess_logistic, maxfev=1000000)
y_fit_logistic = logistic_growth(x_data, *params_logistic)
beta_logistic, x0_logistic = params_logistic  # Parameters of the logistic model
residuals_logistic = y_scaled - y_fit_logistic
rss_logistic = np.sum(residuals_logistic ** 2)
k_logistic = 2  # Number of parameters
bic_logistic = calculate_bic(n, rss_logistic, k_logistic)

# Compute R² score
r2_logistic = r2_score(y_scaled, y_fit_logistic)

# Display R² score
print(f"Results for {communication_range}:")
print(f"  Logistic Growth R2: {r2_logistic}")

# Display BIC result
print(f"BIC for Logistic Growth Model: {bic_logistic}")
  

# Store parameters, R2, and BIC in a DataFrame
r2_results = pd.DataFrame({
    'Range':[communication_range],
    'Model': ['Logistic Growth'],
    'beta': [beta_logistic],
    'x0': [x0_logistic],
    'R2': [r2_logistic],
    'BIC': [bic_logistic]
})
print(r2_results)
    
# Output R2 results to CSV
r2_results.to_csv(f'R2_{communication_range}.csv', index=False)

# Plot fitting results of the logistic growth model
plt.figure(figsize=(10, 6))
plt.scatter(x_data, y_scaled, label='Observed Data', color='black')
plt.plot(x_data, y_fit_logistic, label=f'Logistic Growth (R$^{2}$={r2_logistic:.3f}, BIC={bic_logistic:.3f})', color='purple', linestyle='--')
plt.xlabel('Penetration Rate')
plt.ylabel('CO$_{2}$ Emissions')
plt.title(f'Logistic Growth Curve Fitting')
plt.legend()
plt.savefig(f'logistic_fit_{communication_range}.png')
plt.close()

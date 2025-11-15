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

# ======================================
# Load the Excel file
# ======================================
df = pd.read_excel("avg.xlsx")

# Automatically get min/max from the entire dataset
y_min = df["Total CO2 Emissions"].min()
y_max = df["Total CO2 Emissions"].max()

print("y_min =", y_min)
print("y_max =", y_max)

results = []

# ======================================
# Get unique communication ranges automatically
# (Remove 0, keep only >0)
# ======================================
communication_ranges = sorted(
    df["Communication range"].unique()
)

communication_ranges = [r for r in communication_ranges if r != 0]

print("Automatically detected ranges:", communication_ranges)

# ===========================================
# Loop over automatically extracted ranges
# ===========================================
for communication_range in communication_ranges:

    print(f"\n===== Processing Range = {communication_range} =====")

    # Extract rows where Communication range is 0 or selected range
    df_sub = df[df["Communication range"].isin([0, communication_range])]

    df_range_0 = df_sub[df_sub["Communication range"] == 0]
    df_range_c = df_sub[df_sub["Communication range"] == communication_range]

    # Skip when no data
    if df_range_c.empty:
        print(f"No data for range {communication_range}. Skipping.")
        continue

    # Lists
    x_data = df_range_0["Penetration Rate of Connected Autonomous Vehicles (CAVs)"].tolist() \
             + df_range_c["Penetration Rate of Connected Autonomous Vehicles (CAVs)"].tolist()
    y_data = df_range_0["Total CO2 Emissions"].tolist() \
             + df_range_c["Total CO2 Emissions"].tolist()

    # Convert to NumPy array
    x_data = np.array(x_data, dtype=float)
    y_data = np.array(y_data, dtype=float)

    n = len(y_data)  # Number of data points

    # Normalize y
    y_scaled = (y_data - y_min) / (y_max - y_min)

    # Curve fitting
    initial_guess_logistic = [np.median(x_data), 1]
    params_logistic, _ = curve_fit(logistic_growth, x_data, y_scaled, p0=initial_guess_logistic, maxfev=1000000)
    y_fit_logistic = logistic_growth(x_data, *params_logistic)
    beta_logistic, x0_logistic = params_logistic  # Parameters of the logistic model
    residuals_logistic = y_scaled - y_fit_logistic
    rss_logistic = np.sum(residuals_logistic ** 2)
    k_logistic = 2  # Number of parameters
    bic_logistic = calculate_bic(n, rss_logistic, k_logistic)

    # R2 / BIC
    residuals = y_scaled - y_fit_logistic
    rss = np.sum(residuals ** 2)
    k = 2

    r2 = r2_score(y_scaled, y_fit_logistic)
    bic = calculate_bic(n, rss, k)

    # Append result
    results.append([communication_range, beta_logistic, x0_logistic, r2, bic])

    # Plot
    sort_idx = np.argsort(x_data)
    plt.figure(figsize=(10, 6))
    plt.scatter(x_data[sort_idx], y_scaled[sort_idx], label='Observed (scaled)')
    plt.plot(x_data[sort_idx], y_fit_logistic[sort_idx],
             label=f'Logistic Fit (R2={r2:.3f}, BIC={bic:.3f})',
             linestyle='--')
    plt.xlabel('Penetration Rate')
    plt.ylabel('Scaled CO2 Emissions')
    plt.title(f'Logistic Fit for Communication Range = {communication_range}')
    plt.legend()
    plt.tight_layout()
    plt.savefig(f"logistic_fit_{communication_range}.png")
    plt.close()

# ======================================
# Save all results to CSV
# ======================================
df_results = pd.DataFrame(
    results,
    columns=['Range', 'beta', 'x0', 'R2', 'BIC']
)

df_results.to_csv("curve_fitting.csv", index=False)

print("\n==== All ranges processed! ====")
print(df_results)

plt.close()

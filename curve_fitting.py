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

communication_range = input('communication_range:')

# Penetration rate data
x_data = np.array([0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1])

# CO₂ emissions
if communication_range=='5':
    y_data = np.array([173797.4219, 174384.0625, 169448.7969, 171101.8125, 169655.4375, 169039.2969, 165311.2031, 162687.8438, 159307.5781, 157296.3438, 154428.6406])
elif communication_range=='10':
    y_data = np.array([173797.4219, 172084.2188, 172708.7344, 167003.7969, 165683.6875, 164737.4531, 160131.4844, 156260.9219, 152959.3594, 151459.3906, 151185.25])
elif communication_range=='15':
    y_data = np.array([173797.4219, 171937.7969, 171842.2188, 168048.3906, 163951.5156, 161249.1875, 156756.8906, 153966.1094, 152226.625, 148466.8281, 145719.3906])
elif communication_range=='20':
    y_data = np.array([173797.4219, 171237.1406, 168877.0156, 167832.0156, 163242.8594, 160297.375, 157557.0625, 154239.9375, 150265.7969, 145358.5625, 142300.2344])
elif communication_range=='25':
    y_data = np.array([173797.4219, 175556.3906, 171422.6719, 168029.375, 163793.8906, 159190.6875, 156847.625, 150266.5156, 149353.9063, 144061.5313, 140694.8281])
elif communication_range=='30':
    y_data = np.array([173797.4219, 170687.8906, 170133.25, 168208.0938, 162077.8125, 158300.7969, 155099.6406, 151786.9531, 146415.8438, 143871.6406, 138717.375])
elif communication_range=='35':
    y_data = np.array([173797.4219, 170976.0469, 169280.4688, 166233.5781, 162615, 157957.6563, 154871.7969, 151050.5, 144500.8438, 143112.1719, 137608.6875])
elif communication_range=='40':
    y_data = np.array([173797.4219, 170591.9688, 172147.6406, 165109.1719, 164265.5625, 158926.4531, 151910.8594, 149895.9844, 145028.3281, 141998.1719, 136997.1719])
elif communication_range=='45':
    y_data = np.array([173797.4219, 170665.25, 168424.3438, 166203.5, 164397.6719, 158952.0469, 155097.9375, 150941.8125, 147762.7969, 140295.7344, 136874.6719])
elif communication_range=='50':
    y_data = np.array([173797.4219, 171559.125, 167930.75, 167519.4219, 161691.2344, 162016.1719, 152685.4219, 150070.5, 145161.6094, 140473.7969, 138044.2188])
elif communication_range=='55':
    y_data = np.array([173797.4219, 174130.6875, 169143.5469, 166758.8906, 161180.8906, 157327.2813, 156557.8125, 151839.3281, 145758.5, 141974.7969, 136861])
elif communication_range=='60':
    y_data = np.array([173797.4219, 172707.0156, 172850.75, 170327.4531, 163783.6875, 155833.6563, 153071.3125, 150540.2813, 144597.6563, 140539.4531, 138191.0625])
elif communication_range=='65':
    y_data = np.array([173797.4219, 173431.4219, 167519.3906, 167283.6094, 162569.9063, 156358.4219, 153492.7656, 151271.75, 147718.2188, 140782.1875, 138476.0938])
elif communication_range=='70':
    y_data = np.array([173797.4219, 173730.0781, 172644.8438, 167130.1406, 163162.8594, 158348.3906, 151601.0938, 149499.5313, 144809.25, 141434.3125, 137732.4531])
elif communication_range=='75':
    y_data = np.array([173797.4219, 170822.5938, 169792.9063, 168819.5469, 162983.1719, 157780.3438, 157476.4219, 146401.6719, 144741.3125, 141159.9531, 134875.6094])
elif communication_range=='80':
    y_data = np.array([173797.4219, 172593.3906, 171703.2188, 168648.7656, 160465.3438, 155974.9375, 154345.25, 148883.7969, 146294.2188, 141705.0938, 136236.7031])
elif communication_range=='85':
    y_data = np.array([173797.4219, 169340.1094, 171364.8594, 168200.6563, 164123.9063, 158600.4219, 153546.4531, 149736.6719, 144217.5156, 141245, 137590.7188])
elif communication_range=='90':
    y_data = np.array([173797.4219, 171441.9844, 169013.0469, 168514.5938, 163137.25, 159962.4375, 153913.3438, 149595.7656, 144933.3594, 142450.5625, 135811.5469])
elif communication_range=='95':
    y_data = np.array([173797.4219, 173176.9844, 172492.125, 164506.1563, 163649.3594, 156571.5781, 156103.9063, 151286.0156, 144920.5156, 140954.3281, 137757.2188])
elif communication_range=='100':
    y_data = np.array([173797.4219, 171397.7656, 168870.0313, 164145.4063, 165294.375, 158348.3594, 154436.9219, 149551.5156, 145456.5, 140548.0156, 134942.8281])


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
print(f"  Logistic Growth R²: {r2_logistic}")

# Display BIC result
print(f"BIC for Logistic Growth Model: {bic_logistic}")
  

# Store parameters, R², and BIC in a DataFrame
r2_results = pd.DataFrame({
    'Range':[communication_range],
    'Model': ['Logistic Growth'],
    'beta': [beta_logistic],
    'x0': [x0_logistic],
    'R²': [r2_logistic],
    'BIC': [bic_logistic]
})
print(r2_results)
    
# Output R² results to CSV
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

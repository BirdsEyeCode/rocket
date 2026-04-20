import pandas as pd
import matplotlib.pyplot as plt

# Load CSV
data = pd.read_csv("rocket.csv", skiprows=1)
data.columns = data.columns.str.strip()

max_height = data["Height"].max()
max_height_time = data.loc[data["Height"].idxmax(), "Time"]
max_velocity = data["Velocity"].max()
max_velocity = data.loc[data["Velocity"].idxmax(), "Height"]
max_velocity_time = data.loc[data["Velocity"].idxmax(), "Time"]




#Height plot
plt.figure()
plt.plot(data["Time"], data["Height"])
plt.xlabel("Time (s)")
plt.ylabel("Height (m)")
plt.axvline(max_height_time, color='red')
plt.axhline(max_height, color='red')
plt.text(max_height_time - 10, max_height + 1, f"Apogee: {max_height} m")
plt.axvline(max_velocity_time, color='green')
plt.axhline(max_velocity, color='green')
plt.text(max_velocity_time - 8, max_velocity + 1, f"Max Velocity: {max_velocity} m/s")
plt.title("Rocket Height vs Time")
plt.grid()

plt.savefig("height_plot.png")

#Velocity plot
plt.figure()
plt.plot(data["Time"], data["Velocity"])
plt.xlabel("Time (s)")
plt.ylabel("Velocity (m/s)")
plt.title("Rocket Velocity vs Time")
plt.grid()

plt.savefig("velocity_plot.png")

#Acceleration plot
plt.figure()
plt.plot(data["Time"], data["Acceleration"])
plt.xlabel("Time (s)")
plt.ylabel("Acceleration")
plt.title("Rocket Acceleration vs Time")
plt.grid()

plt.savefig("acceleration_plot.png")

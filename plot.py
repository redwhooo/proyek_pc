import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("results.csv")

# rata-rata
avg = df.groupby("threads")["time"].mean()

threads = avg.index
times = avg.values

# speedup
serial_time = df[df["threads"] == 1]["time"].mean()

speedup = serial_time / avg
efficiency = speedup / threads

# thread vs time
plt.figure()
plt.plot(threads, times, marker='o')
plt.title("Threads vs Execution Time")
plt.xlabel("Threads")
plt.ylabel("Time (ms)")
plt.grid()
plt.show()

# thread vs speedup
plt.figure()
plt.plot(threads, speedup, marker='o')
plt.title("Threads vs Speedup")
plt.xlabel("Threads")
plt.ylabel("Speedup")
plt.grid()
plt.show()

# thread vs efficiency
plt.figure()
plt.plot(threads, efficiency, marker='o')
plt.title("Threads vs Efficiency")
plt.xlabel("Threads")
plt.ylabel("Efficiency")
plt.grid()
plt.show()
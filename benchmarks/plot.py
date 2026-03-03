import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("build/results.csv")

plt.figure()
plt.plot(df["Threads"], df["ConcurrentHashMap"]/1e6, marker='o')
plt.plot(df["Threads"], df["MutexMap"]/1e6, marker='o')

plt.xlabel("Number of Threads")
plt.ylabel("Throughput (Million ops/sec)")
plt.title("Scalability Comparison")
plt.legend(["ConcurrentHashMap", "MutexMap"])
plt.grid(True)

plt.savefig("scalability.png")
plt.show()

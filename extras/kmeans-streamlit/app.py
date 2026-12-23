import streamlit as st
import numpy as np
import matplotlib.pyplot as plt
from sklearn.cluster import KMeans
from sklearn.datasets import make_blobs

plt.rcParams['font.sans-serif'] = ['SimHei', 'Microsoft YaHei']
plt.rcParams['axes.unicode_minus'] = False

st.set_page_config(page_title="K-Means 聚类演示", layout="wide")

st.title("K-Means 聚类算法动态演示")

st.sidebar.header("参数设置")

st.sidebar.subheader("数据集设置")
true_clusters = st.sidebar.slider("实际类别数量", 2, 10, 3)
n_samples = st.sidebar.slider("样本生成数量", 100, 1000, 300)
cluster_std = st.sidebar.slider("数据标准差", 0.5, 5.0, 1.0)

st.sidebar.subheader("模型设置")
k_value = st.sidebar.slider("K值（簇数量）", 2, 10, 3)

X, y_true = make_blobs(n_samples=n_samples, centers=true_clusters, cluster_std=cluster_std, random_state=42)

kmeans = KMeans(n_clusters=k_value, random_state=42, n_init=10)
y_pred = kmeans.fit_predict(X)
centroids = kmeans.cluster_centers_

fig, ax = plt.subplots(figsize=(10, 8))
ax.grid(True, alpha=0.3)
scatter = ax.scatter(X[:, 0], X[:, 1], c=y_pred, cmap='viridis', alpha=0.6, s=30)
ax.scatter(centroids[:, 0], centroids[:, 1], c='red', marker='X', s=250, edgecolors='black', linewidths=2, label='聚类中心')
ax.legend(loc='upper right')
ax.set_xlabel("X")
ax.set_ylabel("Y")
ax.set_title("K-Means 聚类结果")
st.pyplot(fig)

st.markdown("""
**💡 互动提示**：尝试让 **K值** 不等于 **实际类别数量**，观察 K-Means 是如何强行分割数据的。

这展示了 K-Means 算法的一个重要局限性：它假设数据可以被划分为 K 个簇，即使实际数据的类别结构与 K 值不匹配，算法仍然会强制将数据分成 K 个簇。
""")
# Random Forest 随机森林模型

![alt text](image.png)
先放一下kaggle上的解释（doge）

### 1.决策树
随机森林由许多决策树构成，而决策树会根据数据中的某些特征(Feature)进行判断。

以 Titanic 为例，一个人能否存活，取决于：

    - Sex
    - Siblings & Spouses
    - Parents & Children
    ...

最后以此得到一个预测结果 survival or not

但单棵决策树有一个问题：过拟合（overfitting）

因为单一决策树不易忽略训练集中的部分细节和噪音，容易将部分特例当成规律，从而导致方差过大。

而随机森林算法通过建立大量不同的决策树，根据其综合预测结果降低模型的不稳定性。

### 2.Bootstrap Sampling 自助采样&Random Feature Seletion 随机特征选择

自助采样和随机特征选择是RF的两个随机机制。

自助采样：从原始数据中进行有放回抽样，以此对每棵树生成不同的训练数据集。

随机特征选择：决策树每次分裂节点时不查看全部特征，而是随机选取其中的一部分进行比较。

![](image-1.png)

最后对所有决策树的output进行投票，得出结果。


## sklearn.ensemble 的 RF 实现：

https://github.com/scikit-learn/scikit-learn/blob/main/sklearn/ensemble/_forest.py

### fit(): 模型训练过程
```python
from sklearn.ensemble import RandomForestClassifier

model = RandomForestClassifier(
    n_estimators=100,
    max_features="sqrt",
    bootstrap=True,
    random_state=42
)

model.fit(X_train, y_train)
```

在bootstrap中，并不必要将抽出样本进行复制，而是可以统计其出现的次数作为权重。然后将这些权重传给决策树的训练过程。

```python
sample_counts = np.bincount(
    indices,
    minlength=n_samples
)

curr_sample_weight = sample_counts
```

同时，这里 `max_features="sqrt"` 表示每个节点在寻找最佳分裂时会随机考虑 $\sqrt n$ 个特征。

### predict(): 模型预测过程
假设我们有一个新样本：
$$ X_{\text{new}}=[2.5,3.1,1.8] $$

它会被送入森林中的每一棵树。

但 Scikit-learn 的 RandomForestClassifier 并不是简单地统计每棵树最终预测的类别，然后直接多数投票。实际上它是先平均每棵树输出的类别概率，再选择其中概率最大的类别。

```python
# 伪代码：简化后的预测逻辑

all_proba = []

for tree in model.estimators_:
    proba = tree.predict_proba(X)
    all_proba.append(proba)

# 对所有树的预测概率取平均
final_proba = np.mean(all_proba, axis=0)

# 选择概率最大的类别
prediction = np.argmax(final_proba, axis=1)
```

实际源码中，使用累加的方式计算平均概率，并且会考虑多输出分类等情况。
  
   
<br>   
<br>
<br>



Q：为什么随机森林在每个节点随机选择特征，而不是每棵树开始时就随机选择一组特征？
  

<br>    
<br>   

        
另外，附上 Titanic 的一次提交代码：

```python
from sklearn.ensemble import RandomForestClassifier

y = train_data["Survived"]

features = ["Pclass", "Sex", "SibSp", "Parch"]
X = pd.get_dummies(train_data[features])
X_test = pd.get_dummies(test_data[features])

model = RandomForestClassifier(n_estimators=100, max_depth=5, random_state=1)
model.fit(X, y)
predictions = model.predict(X_test)

output = pd.DataFrame({'PassengerId': test_data.PassengerId, 'Survived': predictions})
output.to_csv('submission.csv', index=False)
print("Your submission was successfully saved!")
```

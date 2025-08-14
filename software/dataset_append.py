"""
For ESN and DFR,
we should know the length of each time series.
While the data is valid (= Network must process),
check num is 1, otherwise 0.
Dataset added check num is dataset_append.
"""

import numpy as np

def append(arr):
    check = np.zeros((arr.shape[0],arr.shape[1],1))
    for i in range(arr.shape[0]):
        j = arr.shape[1]-1
        while(1):
            check[i][j][0] = 1
            if(np.any(arr[i][j]!=0.0)):
                break
            j -= 1
    new_arr = np.concatenate([arr,check],2)
    return new_arr
    
def func(benchmark):
    dataset = np.load('dataset/'+benchmark+'.npz')
    X = dataset['X'] # ex)ARAB:(6600,93,13)
    Y = dataset['Y'] # ex)ARAB:(6600,10)
    Xte = dataset['Xte'] # ex)ARAB:(2200,93,13)
    Yte = dataset['Yte'] # ex)ARAB:(2200,10)
    
    X_append = append(X) # ex)ARAB:(6600,93,14)
    Xte_append = append(Xte) # ex)ARAB:(2200,93,14)
    
    np.savez('dataset_append/'+benchmark, X=X_append, Y=Y, Xte=Xte_append, Yte=Yte)

for benchmark in ['AUS','ARAB','CMU','CHAR','ECG','JPVOW',
                  'KICK','LIB','NET','UWAV','WAF','WALK']:
    print(benchmark)
    func(benchmark)
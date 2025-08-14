"""
Some of raw datasets have inproper shape.
This .py file modifies some datasets to proper shape.
"""

import numpy as np

def to_one_hot(arr):
    class_num = int(np.max(arr))
    new_arr = np.zeros((len(arr),class_num),int)
    for i in range(len(arr)):
        new_arr[i][int(arr[i])-1] = 1
    return new_arr
    
def func(benchmark):
    dataset = np.load('dataset_raw/'+benchmark+'.npz')
    X = dataset['X'] # ex)WALK:(28,1918,62)
    Y_raw = dataset['Y'] # ex)WALK:(28,1)
    Xte = dataset['Xte'] # ex)WALK:(16,1918,62)
    Yte_raw = dataset['Yte'] # ex)WALK:(16,1)
    
    Y = to_one_hot(Y_raw)
    Yte = to_one_hot(Yte_raw)
    
    np.savez('dataset/'+benchmark, X=X, Y=Y, Xte=Xte, Yte=Yte)

for benchmark in ['CMU','KICK','WALK']:
    func(benchmark)
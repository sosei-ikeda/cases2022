import numpy as np
from model import RC

result = np.zeros((7,4))
param = np.array([[0.03,1],[0.3,0.1],[0.1,0.1],[0.03,1],[0.03,1],[0.03,1],[0.03,1]])
representation = ['LRS','DRS','MRS_upad','MRS_xpad','OMS','RMS','DPRR']

p = 2
theta = 0.25
beta = 0.01
lamb = 1

path = 'dataset_append/ARAB.npz'
dataset = np.load(path)
train_input = dataset['X'] # ex)ARAB:(6600,93,13)
train_output = dataset['Y'] # ex)ARAB:(6600,10)
test_input = dataset['Xte'] # ex)ARAB:(2200,93,13)
test_output = dataset['Yte'] # ex)ARAB:(2200,10)

for i in range(len(representation)):
    r = representation[i]
    input_scale = param[i][0]
    eta = param[i][1]
    for m in [3,4,5,6]:
        print(r,m)
        model = RC(train_input.shape[2]-1, train_output.shape[1],
                   m, p, theta, input_scale, eta, r, beta, lamb, Tmax=train_input.shape[1])
        print('train start')
        Wout = model.train(train_input, train_output)
        print('predict start (test)')
        test_pred = model.predict(test_input)
        test_label = model.label(test_output)
        test_ACC = model.ACC(test_pred, test_label)
        print(test_ACC)
        result[i][m-3] = test_ACC

np.savetxt('result/result_representation.txt',result)
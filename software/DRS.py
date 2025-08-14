import numpy as np
from model import RC

path_name = np.loadtxt('param/param_DRS.csv', dtype=str, delimiter=',', skiprows=1, usecols=[0])
param = np.loadtxt('param/param_DRS.csv', delimiter=',', skiprows=1, usecols=[1,2,3,4])

result = np.zeros(12)

m = 5
p = 2
r = 'DRS'
lamb = 1

for i in range(len(path_name)):
    print(path_name[i])
    
    path = 'dataset_append/'+path_name[i]+'.npz'
    input_scale = param[i][0]
    eta = param[i][1]
    theta = param[i][2]
    beta = param[i][3]
    
    dataset = np.load(path)
    
    train_input = dataset['X'] # ex)ARAB:(6600,93,13)
    train_output = dataset['Y'] # ex)ARAB:(6600,10)
    test_input = dataset['Xte'] # ex)ARAB:(2200,93,13)
    test_output = dataset['Yte'] # ex)ARAB:(2200,10)
    
    model = RC(train_input.shape[2]-1, train_output.shape[1],
               m, p, theta, input_scale, eta, r, beta, lamb)
    
    print('train start')
    Wout = model.train(train_input, train_output)
    
    print('predict start (test)')
    test_pred = model.predict(test_input)
    test_label = model.label(test_output)
    test_ACC = model.ACC(test_pred, test_label)
    
    print(test_ACC)
    
    result[i] = test_ACC
    
# np.savetxt('result/result_DRS.txt',result)
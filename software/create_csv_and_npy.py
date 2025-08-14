import numpy as np
import os
from model import RC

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


path = 'dataset/ARAB.npz'
m = 5
p = 2
r = 'DPRR'
lamb = 1

try:
    os.mkdir(f"synthesis/{path.split('.')[0].split('/')[1]}")
except:
    pass

dataset = np.load(path)
Xte = dataset['Xte']
Yte = dataset['Yte']
Xte_max = np.max(np.abs(Xte))

Xte_append = append(Xte/Xte_max*(2**20.5))

np.savez('synthesis/ARAB', Xte=Xte_append, Yte=Yte)
for i in range(Xte.shape[0]):
    np.savetxt(f"synthesis/{path.split('.')[0].split('/')[1]}/U_{i}.csv", Xte_append[i], delimiter=',')


path_name = np.loadtxt('param/param_DPRR.csv', dtype=str, delimiter=',', skiprows=1, usecols=[0])
param = np.loadtxt('param/param_DPRR.csv', delimiter=',', skiprows=1, usecols=[1,2,3,4])

i = 0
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

print(Wout.shape,model.Input.Win.shape)
np.save('synthesis/Wout_DPRR', Wout)
np.save('synthesis/M_DPRR', model.Input.Win*Xte_max/(2**20.5))



r = 'DRS'
path_name = np.loadtxt('param/param_DRS.csv', dtype=str, delimiter=',', skiprows=1, usecols=[0])
param = np.loadtxt('param/param_DRS.csv', delimiter=',', skiprows=1, usecols=[1,2,3,4])

i = 0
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

print(Wout.shape,model.Input.Win.shape)
np.save('synthesis/Wout_DRS', Wout)
np.save('synthesis/M_DRS', model.Input.Win*Xte_max/(2**20.5))
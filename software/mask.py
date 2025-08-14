import numpy as np
import matplotlib.pyplot as plt

seed = 2

class Mask:
    def __init__(self, N_x):
        np.random.seed(seed=seed)
        self.Win = (-1)**np.random.randint(0, 2, (N_x))
    
    def __call__(self, u):
        return u*self.Win
    
Input = Mask(10)
U = np.array([0.5,0.3,0.7])
J = np.empty(0)
for i in range(len(U)):
    J = np.append(J,Input(U[i]))
M = np.empty(0)
for i in range(len(U)):
    M = np.append(M,Input(1))
    
t = np.arange(300)

U_plot = np.empty(0)
for i in range(len(U)):
    for j in range(100):
        U_plot = np.append(U_plot,U[i])
    
M_plot = np.empty(0)
for i in range(len(J)):
    for j in range(10):
        M_plot = np.append(M_plot,M[i])

J_plot = np.empty(0)
for i in range(len(J)):
    for j in range(10):
        J_plot = np.append(J_plot,J[i])

plt.figure()
plt.plot(t/300,U_plot)
plt.tick_params(labelleft=False,labelbottom=False,left=False,bottom=False)
plt.axis('off')
plt.ylim((-1,1))
plt.savefig('result/I.svg')

plt.figure()
plt.plot(t/300,M_plot)
plt.tick_params(labelleft=False,labelbottom=False,left=False,bottom=False)
plt.axis('off')
plt.ylim((-1,1))
plt.savefig('result/M.svg')

plt.figure()
plt.plot(t/300,J_plot)
plt.tick_params(labelleft=False,labelbottom=False,left=False,bottom=False)
plt.axis('off')
plt.ylim((-1,1))
plt.savefig('result/J.svg')
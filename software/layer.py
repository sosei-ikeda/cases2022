import numpy as np

seed = 0

class Mask:
    def __init__(self, N_u, m, input_scale, seed=seed):
        np.random.seed(seed)
        self.Win = self.mls(m, 0).reshape((-1,1))
        for i in range(N_u-1):
            self.Win = np.hstack((self.Win, self.mls(m, i+1).reshape((-1,1))))
        self.Win = -input_scale*(-1)**self.Win
        
    def __call__(self, u):    
        return np.dot(self.Win, u)
    
    def mls(self, m, seed):
        X = np.empty(0, int)
        x = str(bin((seed+1)%(2**m)))[2:m+2].zfill(m)
        zcount = 0
        insert = 0
        for i in range(m):
            X = np.append(X, int(x[i]))
            if(int(x[i])==0):
                zcount += 1
                if(zcount==m-1):
                    insert = len(X)
                    zcount = 0
            else:
                zcount = 0
        for i in range(2**m-1-m):
            if(m==3): #x**3+x+1
                x = X[len(X)-2]^X[len(X)-3]
            elif(m==4): #x**4+x+1
                x = X[len(X)-3]^X[len(X)-4]
            elif(m==5): #x**5+x**2+1
                x = X[len(X)-3]^X[len(X)-5]
            elif(m==6): #x**6+x+1
                x = X[len(X)-5]^X[len(X)-6]
            elif(m==7): #x**7+x+1
                x = X[len(X)-6]^X[len(X)-7]
            elif(m==8): #x**8+x**4+x**3+x**2+1
                x = X[len(X)-4]^X[len(X)-5]^X[len(X)-6]^X[len(X)-8]
            elif(m==9): #x**9+x**4+1
                x = X[len(X)-5]^X[len(X)-9]
            elif(m==10): #x**10+x**3+1
                x = X[len(X)-7]^X[len(X)-10]
            elif(m==11): #x**11+x**2+1
                x = X[len(X)-9]^X[len(X)-11]
            elif(m==12): #x**12+x**6+x**4+x+1
                x = X[len(X)-6]^X[len(X)-8]^X[len(X)-11]^X[len(X)-12]
            else:
                raise ValueError("variable m is invalid")
            X = np.append(X, x)
            if(x==0):
                zcount += 1
                if(zcount==m-1):
                    insert = len(X)
                    zcount = 0
            else:
                zcount = 0
        X = np.insert(X, insert, 0)
        for i in range(m-1):
            X = np.append(X, X[i])
        return X

class DFR:
    def __init__(self, eta, p, N_x, theta):
        self.eta = eta
        self.p = p
        self.N_x = N_x
        self.theta = theta
        self.x_prev = np.zeros(N_x)
        self.exp = np.exp(-self.theta)
    
    def g(self, x, j):
        return self.eta*(x+j)/(1+(x+j)**self.p)
    
    def MG(self, x_prevnode, x_prevstep, j):
        return x_prevnode*self.exp \
            + (1-self.exp)*self.g(x_prevstep,j)
        
    def __call__(self, J):
        X = np.zeros(self.N_x)
        X[0] = self.MG(self.x_prev[self.N_x-1], self.x_prev[0], J[0])
        for i in range(self.N_x-1):
            X[i+1] = self.MG(X[i], self.x_prev[i+1], J[i+1])
        self.x_prev = X
        return self.x_prev
    
    def refresh(self):
        self.x_prev = np.zeros(self.N_x)
    
class Output:
    def __init__(self, N_r, N_y, seed=seed):
        np.random.seed(seed=seed)
        self.Wout = np.random.normal(size=(N_y, N_r))
    
    def __call__(self, r):
        return np.dot(self.Wout, r)
    
    def setweight(self, Wout_opt):
        self.Wout = Wout_opt
        
class Tikhonov:
    def __init__(self, N_r, N_y, beta):
        self.beta = beta
        self.R_RT = np.zeros((N_r, N_r))
        self.D_RT = np.zeros((N_y, N_r))
        self.I = np.identity(N_r)
        
    def __call__(self, d, r):
        r = np.reshape(r, (-1, 1))
        d = np.reshape(d, (-1, 1))
        self.R_RT += np.dot(r, r.T)
        self.D_RT += np.dot(d, r.T)
    
    def get_Wout_opt(self):
        R_pseudo_inv = np.linalg.inv(self.R_RT + self.beta*self.I)
        Wout_opt = np.dot(self.D_RT, R_pseudo_inv)
        return Wout_opt

class pseudo_Tikhonov:
    def __init__(self, N_r, N_y):
        self.D_RT = np.zeros((N_y, N_r))
        
    def __call__(self, d, r):
        r = np.reshape(r, (-1, 1))
        d = np.reshape(d, (-1, 1))
        self.D_RT += np.dot(d, r.T)
    
    def get_Wout_opt(self):
        return self.D_RT
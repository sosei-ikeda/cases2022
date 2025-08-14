import numpy as np
from layer import *

class RC:
    def __init__(self, N_u, N_y, m, p, theta, input_scale, eta, r, beta, lamb, **kwargs):
        """
        kwargs:Wout(if pretrained)
        """
        self.N_u = N_u
        self.N_x = 2**m+m-1
        self.Input = Mask(N_u,m,input_scale)
        self.Reservoir = DFR(eta,p,self.N_x,theta)
        
        self.N_y = N_y
        self.y_prev = np.zeros(N_y)
        self.r = r
        self.beta = beta
        self.lamb = lamb
        
        if('Tmax' in kwargs):
            self.Tmax =kwargs['Tmax']
        
        if(self.r == 'RMS' or self.r == 'DPRR'):
            self.Output = Output(self.N_x*(self.N_x+1)+1, N_y)
        elif(self.r == 'OMS'):
            self.Output = Output(self.N_u*(self.N_x+1)+1, N_y)
        elif(self.r == 'MRS_upad' or self.r == 'MRS_xpad'):
            self.Output = Output(self.N_x*self.Tmax+1, N_y)
        else: # self.r == 'LRS' or 'DRS'
            self.Output = Output(self.N_x+1, N_y)
        
        if('Wout' in kwargs):
            self.Output.setweight(np.load(kwargs['Wout']))

    def progress(self, i, total):
        if((i+1)%int(total/10)==0):
          print(f'{i+1}/{total}')

    def train(self, U, D):
        if(self.r == 'RMS' or self.r == 'DPRR'):
            optimizer = Tikhonov(self.N_x*(self.N_x+1)+1, self.N_y, self.beta) 
        elif(self.r == 'OMS'):
            optimizer = Tikhonov(self.N_u*(self.N_x+1)+1, self.N_y, self.beta) 
        elif(self.r == 'MRS_upad' or self.r == 'MRS_xpad'):
            optimizer = Tikhonov(self.N_x*self.Tmax+1, self.N_y, self.beta) 
        else: # self.r == 'LRS' or 'DRS'
            optimizer = Tikhonov(self.N_x+1, self.N_y, self.beta)
                      
        for i in range(len(U)):
            if(self.r == 'RMS'):
                x_prev = np.zeros(self.N_x)
                r_generator = Tikhonov(self.N_x+1, self.N_x, self.lamb)
            elif(self.r == 'OMS'):
                x_prev = np.zeros(self.N_x)
                r_generator = Tikhonov(self.N_x+1, self.N_u, self.lamb)
            elif(self.r == 'DPRR'):
                x_prev = np.zeros(self.N_x)
                r_generator = pseudo_Tikhonov(self.N_x+1, self.N_x)
            elif(self.r == 'MRS_upad' or self.r == 'MRS_xpad'):
                R = np.zeros((self.Tmax,self.N_x))
            j = 0    
            while(1):
                x_in = self.Input(U[i][j][:U.shape[2]-1])
                x = self.Reservoir(x_in)
                if(self.r == 'RMS' or self.r == 'DPRR'):
                    r_generator(x, np.append(x_prev,1))
                    x_prev = x
                elif(self.r == 'OMS'):
                    r_generator(U[i][j][:U.shape[2]-1], np.append(x_prev,1))
                    x_prev = x
                elif(self.r == 'MRS_upad' or self.r == 'MRS_xpad'):
                    R[j] = x
                elif(self.r == 'DRS'):
                    d = D[i]
                    optimizer(d, np.append(x,1))
                    
                if(self.r == 'MRS_upad'):
                    if(j == self.Tmax-1):
                        break
                else:
                    if(U[i][j][U.shape[2]-1]==1):
                        break
                j += 1
                
            if(self.r == 'RMS' or self.r == 'OMS' or self.r == 'DPRR'):
                d = D[i]
                optimizer(d, np.append(r_generator.get_Wout_opt().reshape(-1),1))  
            elif(self.r == 'MRS_upad' or self.r == 'MRS_xpad'):
                d = D[i]
                optimizer(d, np.append(R.reshape(-1),1))
            elif(self.r == 'LRS'):
                d = D[i]
                optimizer(d, np.append(x,1))
            
            self.Reservoir.refresh()
            self.progress(i, len(U))
            
        self.Output.setweight(optimizer.get_Wout_opt())
        
        return self.Output.Wout
             
    def predict(self, U):
        Y_pred = []
        Length = []
        for i in range(len(U)):
            if(self.r == 'RMS'):
                x_prev = np.zeros(self.N_x)
                r_generator = Tikhonov(self.N_x+1, self.N_x, self.lamb)
            elif(self.r == 'OMS'):
                x_prev = np.zeros(self.N_x)
                r_generator = Tikhonov(self.N_x+1, self.N_u, self.lamb)
            elif(self.r == 'DPRR'):
                x_prev = np.zeros(self.N_x)
                r_generator = pseudo_Tikhonov(self.N_x+1, self.N_x)
            elif(self.r == 'MRS_upad' or self.r == 'MRS_xpad'):
                R = np.zeros((self.Tmax,self.N_x))
            j = 0    
            while(1):
                x_in = self.Input(U[i][j][:U.shape[2]-1])
                x = self.Reservoir(x_in)
                if(self.r == 'RMS' or self.r == 'DPRR'):
                    r_generator(x, np.append(x_prev,1))
                    x_prev = x
                elif(self.r == 'OMS'):
                    r_generator(U[i][j][:U.shape[2]-1], np.append(x_prev,1))
                    x_prev = x
                elif(self.r == 'MRS_upad' or self.r == 'MRS_xpad'):
                    R[j] = x
                elif(self.r == 'DRS'):
                    y_pred = self.Output(np.append(x,1))
                    Y_pred.append(y_pred)
                    
                if(self.r == 'MRS_upad'):
                    if(j == self.Tmax-1):
                        break
                else:
                    if(U[i][j][U.shape[2]-1]==1):
                        break
                j += 1
                
            if(self.r == 'RMS' or self.r == 'OMS' or self.r == 'DPRR'):
                y_pred = self.Output(np.append(r_generator.get_Wout_opt().reshape(-1),1))
                Y_pred.append(y_pred)
            elif(self.r == 'MRS_upad' or self.r == 'MRS_xpad'):
                y_pred = self.Output(np.append(R.reshape(-1),1))
                Y_pred.append(y_pred)
            elif(self.r == 'LRS'):
                y_pred = self.Output(np.append(x,1))
                Y_pred.append(y_pred)
            else: # self.r == 'DRS'
                Length.append(j+1)
            
            self.Reservoir.refresh()
            self.progress(i, len(U))
            
        Y_pred = np.array(Y_pred)
        
        Label = np.empty(0,int)
        if(self.r == 'DRS'):
            start = 0            
            for i in range(len(Length)):
                tmp = Y_pred[start:start+Length[i],:]
                max_index = np.argmax(tmp, axis=1)
                histogram = np.bincount(max_index)
                Label = np.hstack((Label, np.argmax(histogram)))
                start = start + Length[i]           
        else:
            for i in range(len(Y_pred)):
                Label = np.hstack((Label, np.argmax(Y_pred[i]))) 
        return Label
    
    def label(self, Y):
        Label = np.empty(0,int)
        for i in range(len(Y)):
            Label = np.hstack((Label, np.argmax(Y[i]))) 
        return Label
    
    def ACC(self, Label1, Label2):
        count = 0
        for i in range(len(Label1)):
            if Label1[i] == Label2[i]:
                count += 1
        return(count/len(Label1))
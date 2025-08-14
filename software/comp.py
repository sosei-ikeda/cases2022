import numpy as np
import matplotlib.pyplot as plt

name = ['MLP','FCN','ResNet','Encoder','MCDCNN',
        'Time-CNN','TWIESN','DFR_DRS','DFR_DPRR (prop.)']
data = np.loadtxt('result/comp.csv', delimiter=',', skiprows=1, usecols=[1,2,3,4,5,6,7,8,9])
rank = np.zeros((12,9))
acc = np.zeros((12,9))

for i in range(12):
    for j in range(9):
        my_rank = 1
        my_acc = data[i][j] 
        acc[i][j] = data[i][j]
        for k in range(9):
            if(my_acc<data[i][k]):
                my_rank += 1
        rank[i][j] = my_rank

average_rank = np.average(rank,axis=0)
average_acc = np.average(acc,axis=0)
print(average_acc)

# plt.figure()
# for i in range(len(name)):
#     plt.plot(data[16][i]*data[12][i],average_rank[i],'o')
#     plt.annotate(name[i],(data[16][i]*data[12][i],average_rank[i]))
# plt.xlabel('LUT*Latency')
# plt.ylabel('Average Rank')
# plt.xscale('log')
# plt.savefig('result/LUTLatency.svg', bbox_inches='tight', pad_inches=0) 

plt.figure()
for i in range(len(name)):
    if(i==0):
        plt.plot((data[17][i]+data[18][i]+data[19][i])*data[12][i],average_rank[i],'o')
        plt.annotate(name[i],((data[17][i]+data[18][i]+data[19][i])*data[12][i],average_rank[i]-0.3))
    elif(i==6):
        plt.plot((data[17][i]+data[18][i]+data[19][i])*data[12][i],average_rank[i],'o')
        plt.annotate(name[i],((data[17][i]+data[18][i]+data[19][i])*data[12][i],average_rank[i]+0.1))
    else:
        plt.plot((data[17][i]+data[18][i]+data[19][i])*data[12][i],average_rank[i],'o')
        plt.annotate(name[i],((data[17][i]+data[18][i]+data[19][i])*data[12][i],average_rank[i]))
plt.xlabel('Power*Latency')
plt.ylabel('Average Rank')
plt.xscale('log')
plt.savefig('result/PowerLatency.svg', bbox_inches='tight', pad_inches=0) 

# plt.figure()
# for i in range(len(name)):
#     plt.plot(data[13][i],average_rank[i],'o')
#     plt.annotate(name[i],(data[13][i],average_rank[i]))
# plt.xlabel('BRAM')
# plt.ylabel('Average Rank')
# plt.xscale('log')
# plt.savefig('result/BRAM.svg', bbox_inches='tight', pad_inches=0) 

# plt.figure()
# for i in range(len(name)):
#     plt.plot((data[17][i]+data[18][i]+data[19][i])*data[12][i],average_acc[i],'o')
#     plt.annotate(name[i],((data[17][i]+data[18][i]+data[19][i])*data[12][i],average_acc[i]))
# plt.xlabel('Power*Latency')
# plt.ylabel('Average Accuracy')
# plt.xscale('log')
# plt.savefig('result/PowerLatency2.svg', bbox_inches='tight', pad_inches=0) 

# plt.figure()
# for i in range(len(name)):
#     plt.plot(data[13][i],average_acc[i],'o')
#     plt.annotate(name[i],(data[13][i],average_acc[i]))
# plt.xlabel('BRAM')
# plt.ylabel('Average Accuracy')
# plt.xscale('log')
# plt.savefig('result/BRAM2.svg', bbox_inches='tight', pad_inches=0) 
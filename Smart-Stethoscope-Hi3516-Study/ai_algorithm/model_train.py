import torch
import torch.nn as nn
import torch.nn.functional as F

# 定义轻量级 1D-CNN 网络
# 针对嵌入式端优化：层数少，卷积核小
class HeartSoundCNN(nn.Module):
    def __init__(self, num_classes=2):
        super(HeartSoundCNN, self).__init__()
        # 输入形状: [Batch, 1, 40] (假设 40 个 MFCC 特征)
        
        # 第一层卷积
        self.conv1 = nn.Conv1d(in_channels=1, out_channels=16, kernel_size=3, padding=1)
        self.bn1 = nn.BatchNorm1d(16)
        
        # 第二层卷积
        self.conv2 = nn.Conv1d(in_channels=16, out_channels=32, kernel_size=3, padding=1)
        self.bn2 = nn.BatchNorm1d(32)
        
        # 全连接层
        self.fc1 = nn.Linear(32 * 10, 64) # 假设经过池化后长度为10
        self.fc2 = nn.Linear(64, num_classes)

    def forward(self, x):
        # Conv1 -> BN -> ReLU -> MaxPool
        x = F.max_pool1d(F.relu(self.bn1(self.conv1(x))), kernel_size=2)
        
        # Conv2 -> BN -> ReLU -> MaxPool
        x = F.max_pool1d(F.relu(self.bn2(self.conv2(x))), kernel_size=2)
        
        # Flatten
        x = x.view(x.size(0), -1)
        
        # FC Layers
        x = F.relu(self.fc1(x))
        x = self.fc2(x)
        return x

if __name__ == "__main__":
    # 模拟输入数据进行测试
    model = HeartSoundCNN()
    dummy_input = torch.randn(1, 1, 40) # Batch size 1, 1 Channel, 40 Features
    output = model(dummy_input)
    print(f"Model Output Shape: {output.shape}")
    print("Model definition verified.")
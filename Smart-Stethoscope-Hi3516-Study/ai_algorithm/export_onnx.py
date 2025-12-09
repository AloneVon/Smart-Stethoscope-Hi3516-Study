import torch
from model_train import HeartSoundCNN

def export_model():
    # 1. 加载模型
    model = HeartSoundCNN()
    model.eval() # 切换到推理模式

    # 2. 创建虚拟输入 (必须和模型输入尺寸一致)
    dummy_input = torch.randn(1, 1, 40, requires_grad=True)

    # 3. 导出为 ONNX
    output_file = "heart_sound_model.onnx"
    torch.onnx.export(model,               # 运行的模型
                      dummy_input,         # 模型输入
                      output_file,         # 导出路径
                      export_params=True,  # 存储权重
                      opset_version=11,    # ONNX 版本
                      do_constant_folding=True, 
                      input_names = ['input'],   # 输入节点名
                      output_names = ['output'], # 输出节点名
                      dynamic_axes={'input' : {0 : 'batch_size'}, 'output' : {0 : 'batch_size'}})
    
    print(f"Successfully exported model to {output_file}")

if __name__ == "__main__":
    export_model()
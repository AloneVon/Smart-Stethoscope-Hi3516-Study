# Smart Stethoscope: Hi3516 Audio Analysis Core

## 📖 项目简介 (Introduction)
本项目是基于 **HiSilicon Hi3516DV300** 平台的智能听诊器项目的**核心算法验证与底层驱动复现**仓库。
项目旨在解决嵌入式环境下的实时心音分类问题，打通了从 **Audio Capture (ALSA)** 到 **Feature Extraction (MFCC)** 再到 **Edge AI Inference (ONNX)** 的完整技术链路。

重点验证内容：
* **Linux Audio**: 基于 ALSA (Advanced Linux Sound Architecture) 的高保真音频采集。
* **Deep Learning**: 设计轻量级 **1D-CNN** 网络处理时序信号，并通过 **ONNX** 中间格式进行跨平台部署。
* **Signal Processing**: 心音信号的预处理与 MFCC 特征提取流程。

## 🛠 技术栈 (Tech Stack)
* **Hardware**: HiSilicon Hi3516DV300 / PC (Simulation)
* **Frameworks**: PyTorch, ONNX, ONNX Runtime
* **Audio**: Linux ALSA Lib, Librosa (Verification)
* **Algorithms**: 1D-CNN (Convolutional Neural Network), MFCC

## 📂 模块说明
* `audio_driver/`: 嵌入式 Linux 音频采集模块 (C/C++)。
* `ai_algorithm/`: PyTorch 模型训练、评估与 ONNX 导出脚本。
* `deployment_sim/`: 基于 ONNX Runtime 的 C++ 推理模拟代码。
# 计算机图形学课后作业

GAMES101 课程作业实现（作业1 ~ 作业8），基于光栅化管线、光线追踪、路径追踪与物理模拟。

---

## 作业1 — 模型变换与投影

实现了完整的 MVP 变换管线：

- **模型变换**：绕 Z 轴旋转矩阵
- **视图变换**：相机观测矩阵
- **透视投影**：透视到正交的挤压矩阵 + 正交投影矩阵
- **视口变换**：将 [-1,1]³ 映射到屏幕空间
- **线框渲染**：Bresenham 画线算法绘制三角形线框

![作业1 结果](results/Assignment1.png)

---

## 作业2 — 三角形光栅化与 Z-buffer

在作业1的基础上实现了三角形填充光栅化：

- **三角形内部判断**：使用叉积法判断像素中心是否在三角形内
- **Z-buffer 深度测试**：维护深度缓冲区，正确处理遮挡关系
- **重心坐标插值**：利用重心坐标对颜色进行插值，实现颜色渐变

![作业2 结果](results/Assignment2.png)

---

## 作业3 — 着色与纹理映射

实现了多种着色模型与纹理映射技术：

- **属性插值**：在光栅化过程中插值颜色、法线、纹理坐标与着色坐标
- **Phong 着色模型**：实现环境光（Ambient）、漫反射（Diffuse）、高光（Specular）分量
- **纹理映射**：将纹理颜色作为漫反射系数参与着色
- **法线可视化**：将法线向量映射为颜色可视化
- **Bump Mapping**：利用纹理扰动法线，模拟表面凹凸细节而不改变几何
- **Displacement Mapping**：在 Bump Mapping 基础上进一步位移顶点位置，产生真实的几何细节

Phong 着色 | 纹理映射
:---:|:---:
![phong](results/Assignment3/output_phone.png) | ![texture](results/Assignment3/output_texture.png)

法线可视化 | Bump Mapping | Displacement Mapping
:---:|:---:|:---:
![normal](results/Assignment3/output_normal.png) | ![bump](results/Assignment3/output_bump.png) | ![displacement](results/Assignment3/output_displacement.png)

---

## 作业4 — Bezier 曲线

实现了 Bezier 曲线的绘制：

- **Naive Bezier**：直接使用三次 Bezier 参数方程计算曲线点
- **de Casteljau 算法**：递归地通过线性插值求解 Bezier 曲线上的点
- **抗锯齿**：对曲线附近的像素根据到曲线的距离进行颜色衰减，实现平滑边缘

![作业4 结果](results/Assignment4.png)

---

## 作业5 — 光线追踪（Whitted-style）

实现了 Whitted 风格光线追踪算法：

- **光线生成**：从相机向每个像素中心发射主光线
- **光线求交**：实现光线与球体、三角形网格的求交
- **反射与折射**：根据 Fresnel 方程计算反射/折射比例，递归追踪反射与折射光线
- **Phong 光照**：对漫反射/光泽表面使用 Phong 模型着色
- **阴影**：向光源发射阴影光线判断是否被遮挡

![作业5 结果](results/Assignment5.png)

---

## 作业6 — BVH 加速结构

在光线追踪中引入 BVH 加速求交：

- **BVH 构建**：基于质心的空间划分递归构建层次包围盒树
- **BVH 求交遍历**：从根节点递归遍历，先判断光线是否与 AABB 相交，仅在叶节点执行精确求交
- **最近交点选择**：在左右子树中选取距离更近的交点

![作业6 结果](results/Assignment6.png)

---

## 作业7 — 路径追踪

实现了基于蒙特卡洛积分的路径追踪算法：

- **直接光照**：在光源上按面积均匀采样，计算来自光源的直接照射
- **间接光照**：按材质 BRDF 采样出射方向，递归追踪弹射光线
- **俄罗斯轮盘赌**：以一定概率终止递归，保证无偏估计
- **Cornell Box**：渲染经典 Cornell Box 场景，包含漫反射墙面与面光源

![作业7 结果](results/Assignment7.png)

---

## 作业8 — 绳索模拟

实现了基于质点-弹簧系统的绳索物理模拟：

- **质点-弹簧系统**：沿绳索均匀分布质点，相邻质点间以弹簧连接
- **胡克定律**：根据弹簧伸长量计算弹性力
- **显式欧拉法（Semi-implicit Euler）**：先更新速度再更新位置，加入阻尼提高稳定性
- **Verlet 积分法**：基于位置差分更新，天然具有数值阻尼效果

![作业8 结果](results/Assignment8.png)

% =========================================================================
% File: na.m
% Purpose / 用途:
%   Dual-ended SiPM coincidence / geometric-mean energy spectrum analysis for
%   Na-22 (511 keV positron annihilation gamma) at 5 mm, 15 mm, and 25 mm offsets.
%   Na-22 放射源多距离（5/15/25 mm）双端读出几何平均能量响应直方图分析。
%
% Principle / 原理说明:
%   Reads paired ch1 (left SiPM) and ch2 (right SiPM) .wfm captures and computes
%   Q_geom = sqrt(|sum(V_ch1) .* sum(V_ch2)|) to cancel exponential light
%   attenuation along the 400 mm EJ-200 plastic scintillator bar.
%
% Requires / 依赖:
%   read_wfm_data.m and local Tektronix .wfm files (na5/na15/na25_ch1/ch2.wfm).
% =========================================================================
clear all;clc;
[voltage_osc11, time_osc11, sampling_rate11, pulse_length11, pulse_num11] = read_wfm_data("./na5_ch1.wfm");
figure(3);
for i=1:100
    plot(time_osc11,voltage_osc11(i,:));
    hold on;
    
end

[voltage_osc12, time_osc12, sampling_rate12, pulse_length12, pulse_num12] = read_wfm_data("./na5_ch2.wfm");
%a=[sum(voltage_osc11,2),sum(voltage_osc2,2)];
v11=(sum(voltage_osc11,2).*sum(voltage_osc12,2));
figure(1)
v12=(abs(v11.^0.5));
histogram(v12,'BinWidth',0.5);
hold on;
[voltage_osc21, time_osc21, sampling_rate21, pulse_length21, pulse_num21] = read_wfm_data("./na15_ch1.wfm");
[voltage_osc22, time_osc22, sampling_rate22, pulse_length22, pulse_num22] = read_wfm_data("./na15_ch2.wfm");
%a=[sum(voltage_osc21,2),sum(voltage_osc22,2)];
v21=(sum(voltage_osc21,2).*sum(voltage_osc22,2));
v22=(abs(v21.^0.5));
histogram(v22,'BinWidth',0.5);
hold on;
[voltage_osc31, time_osc31, sampling_rate31, pulse_length31, pulse_num31] = read_wfm_data("./na25_ch1.wfm");
[voltage_osc32, time_osc32, sampling_rate32, pulse_length32, pulse_num32] = read_wfm_data("./na25_ch2.wfm");
%a=[sum(voltage_osc31,2),sum(voltage_osc32,2)];
v31=(sum(voltage_osc31,2).*sum(voltage_osc32,2));
v32=(abs(v31.^0.5));
histogram(v32,'BinWidth',0.5);
hold on;




% b=sum(a,2);
% 
% histogram(b,500);
% 
%histogram2(sum(voltage_osc,2),sum(voltage_osc2,2),[500,500]);
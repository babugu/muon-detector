% =========================================================================
% File: data1.m
% Purpose / 用途:
%   Dual-ended SiPM geometric-mean energy response analysis for Cs-137
%   (662 keV gamma) at 5 mm, 10 mm, and 15 mm positions (BinWidth = 0.1).
%   Cs-137 放射源多位置（5/10/15 mm）双端读出几何平均能量响应分析。
%
% Requires / 依赖:
%   read_wfm_data.m and local Tektronix .wfm files (csm5/csm10/csm15_ch1/ch2.wfm).
% =========================================================================
clear all;clc;
[voltage_osc11, time_osc11, sampling_rate11, pulse_length11, pulse_num11] = read_wfm_data("./csm5_ch1.wfm");
figure(3);
% for i=1:100
%     plot(time_osc11,voltage_osc11(i,:));
%     hold on;
%     
% end

[voltage_osc12, time_osc12, sampling_rate12, pulse_length12, pulse_num12] = read_wfm_data("./csm5_ch2.wfm");
%a=[sum(voltage_osc11,2),sum(voltage_osc2,2)];
v11=(sum(voltage_osc11,2).*sum(voltage_osc12,2));
figure(1)
v12=(abs(v11.^0.5));
histogram(v12,'BinWidth',0.1);
hold on;
[voltage_osc21, time_osc21, sampling_rate21, pulse_length21, pulse_num21] = read_wfm_data("./csm15_ch1.wfm");
[voltage_osc22, time_osc22, sampling_rate22, pulse_length22, pulse_num22] = read_wfm_data("./csm15_ch2.wfm");
%a=[sum(voltage_osc21,2),sum(voltage_osc22,2)];
v21=(sum(voltage_osc21,2).*sum(voltage_osc22,2));
v22=(abs(v21.^0.5));
histogram(v22,'BinWidth',0.1);
hold on;
[voltage_osc31, time_osc31, sampling_rate31, pulse_length31, pulse_num31] = read_wfm_data("./csm10_ch1.wfm");
[voltage_osc32, time_osc32, sampling_rate32, pulse_length32, pulse_num32] = read_wfm_data("./csm10_ch2.wfm");
%a=[sum(voltage_osc31,2),sum(voltage_osc32,2)];
v31=(sum(voltage_osc31,2).*sum(voltage_osc32,2));
v32=(abs(v31.^0.5));
histogram(v32,'BinWidth',0.1);
hold on;




% b=sum(a,2);
% 
% histogram(b,500);
% 
%histogram2(sum(voltage_osc,2),sum(voltage_osc2,2),[500,500]);
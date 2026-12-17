% =========================================================================
% File: non.m
% Purpose / 用途:
%   No-source (cosmic-ray muon + environmental gamma background) trigger
%   threshold sweep across 5, 10, 15, 25, 40, 50, 60, 70, 80 mV (non* series).
%   无放射源条件下的触发阈值扫描（5–80 mV），用于区分环境本底与宇宙线 Muon 峰。
%
% Requires / 依赖:
%   read_wfm_data.m and local Tektronix .wfm files (non5..non80_ch1/ch2.wfm).
% =========================================================================
clear all;clc;
[voltage_osc11, time_osc11, sampling_rate11, pulse_length11, pulse_num11] = read_wfm_data("./non5_ch1.wfm");
%figure(3);
% for i=1:100
%     plot(time_osc,voltage_osc(i,:));
%     hold on;
%     
% end

[voltage_osc12, time_osc12, sampling_rate12, pulse_length12, pulse_num12] = read_wfm_data("./non5_ch2.wfm");
%a=[sum(voltage_osc11,2),sum(voltage_osc2,2)];
v11=(sum(voltage_osc11,2).*sum(voltage_osc12,2));
figure(1)
v12=(abs(v11.^0.5));
histogram(v12,'BinWidth',0.1);
hold on;

[voltage_osc21, time_osc21, sampling_rate21, pulse_length21, pulse_num21] = read_wfm_data("./non15_ch1.wfm");
[voltage_osc22, time_osc22, sampling_rate22, pulse_length22, pulse_num22] = read_wfm_data("./non15_ch2.wfm");
%a=[sum(voltage_osc21,2),sum(voltage_osc22,2)];
v21=(sum(voltage_osc21,2).*sum(voltage_osc22,2));
v22=(abs(v21.^0.5));
histogram(v22,'BinWidth',0.1);
hold on;
[voltage_osc31, time_osc31, sampling_rate31, pulse_length31, pulse_num31] = read_wfm_data("./non25_ch1.wfm");
[voltage_osc32, time_osc32, sampling_rate32, pulse_length32, pulse_num32] = read_wfm_data("./non25_ch2.wfm");

%a=[sum(voltage_osc31,2),sum(voltage_osc32,2)];
v31=(sum(voltage_osc31,2).*sum(voltage_osc32,2));
v32=(abs(v31.^0.5));
% figure(3);
% for i=1:100
%     plot(time_osc31,v32(i,:));
%     hold on;
%     
% end
histogram(v32,'BinWidth',0.1);
hold on;
[voltage_osc41, time_osc41, sampling_rate41, pulse_length41, pulse_num41] = read_wfm_data("./non40_ch1.wfm");
[voltage_osc42, time_osc42, sampling_rate42, pulse_length42, pulse_num42] = read_wfm_data("./non40_ch2.wfm");
%a=[sum(voltage_osc41,2),sum(voltage_osc42,2)];
v41=(sum(voltage_osc41,2).*sum(voltage_osc42,2));
v42=(abs(v41.^0.5));
histogram(v42,'BinWidth',0.1);
hold on;
[voltage_osc51, time_osc51, sampling_rate51, pulse_length51, pulse_num51] = read_wfm_data("./non50_ch1.wfm");
[voltage_osc52, time_osc52, sampling_rate52, pulse_length52, pulse_num52] = read_wfm_data("./non50_ch2.wfm");
%a=[sum(voltage_osc51,2),sum(voltage_osc52,2)];
v51=(sum(voltage_osc51,2).*sum(voltage_osc52,2));
v52=(abs(v51.^0.5));
histogram(v52,'BinWidth',0.1);
hold on;
[voltage_osc61, time_osc61, sampling_rate61, pulse_length61, pulse_num61] = read_wfm_data("./non60_ch1.wfm");
[voltage_osc62, time_osc62, sampling_rate62, pulse_length62, pulse_num62] = read_wfm_data("./non60_ch2.wfm");
%a=[sum(voltage_osc51,2),sum(voltage_osc52,2)];
v61=(sum(voltage_osc61,2).*sum(voltage_osc62,2));
v62=(abs(v61.^0.5));
histogram(v62,'BinWidth',0.1);
hold on;

[voltage_osc71, time_osc71, sampling_rat71, pulse_length71, pulse_num71] = read_wfm_data("./non10_ch1.wfm");
[voltage_osc72, time_osc72, sampling_rate72, pulse_length72, pulse_num72] = read_wfm_data("./non10_ch2.wfm");
%a=[sum(voltage_osc21,2),sum(voltage_osc22,2)];
v71=(sum(voltage_osc71,2).*sum(voltage_osc72,2));
v72=(abs(v71.^0.5));
histogram(v72,'BinWidth',0.1);
hold on;

[voltage_osc81, time_osc81, sampling_rat81, pulse_length81, pulse_num81] = read_wfm_data("./non70_ch1.wfm");
[voltage_osc82, time_osc82, sampling_rate82, pulse_length82, pulse_num82] = read_wfm_data("./non70_ch2.wfm");
%a=[sum(voltage_osc21,2),sum(voltage_osc22,2)];
v81=(sum(voltage_osc81,2).*sum(voltage_osc82,2));
v82=(abs(v81.^0.5));
histogram(v82,'BinWidth',0.1);
hold on;

[voltage_osc91, time_osc91, sampling_rat91, pulse_length91, pulse_num91] = read_wfm_data("./non80_ch1.wfm");
[voltage_osc92, time_osc92, sampling_rate92, pulse_length92, pulse_num92] = read_wfm_data("./non80_ch2.wfm");
%a=[sum(voltage_osc21,2),sum(voltage_osc22,2)];
v91=(sum(voltage_osc91,2).*sum(voltage_osc92,2));
v92=(abs(v91.^0.5));
histogram(v92,'BinWidth',0.1);
hold on;


% b=sum(a,2);
% 
% histogram(b,500);
% 
%histogram2(sum(voltage_osc,2),sum(voltage_osc2,2),[500,500]);
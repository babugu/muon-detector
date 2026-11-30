function [voltage_osc, time_osc, sampling_rate, pulse_length, pulse_num] = read_wfm_data(file_name, varargin)
% =========================================================================
% File: read_wfm_data.m
% Purpose / 用途:
%   Low-level binary parser for Tektronix oscilloscope WFM#003 (.wfm) files
%   (supports DPO7x and MSO5x FastFrame captures, e.g., Tektronix MSO54).
%   底层解析 Tektronix 示波器 WFM#003 二进制波形文件，支持 FastFrame 多帧批量读取。
%
% Binary Layout Parsed / 解析的二进制结构:
%   - Bytes 0..78   : Static file info (ByteOrder, Version ':WFM#003', NumBytesPerPoint, FastFrame N)
%   - Bytes 78..168 : WFM header (SetType, WfmCnt, DataType)
%   - Bytes 168..488: Explicit Dimension 1/2 (vertical scale/offset/units)
%   - Bytes 488..760: Implicit Dimension 1/2 (horizontal timebase scale/offset -> time_osc in ns)
%   - Curve Buffer  : Per-frame int8/int16 ADC samples -> voltage = DimOffset + DimScale * ADC
%                     followed by per-pulse baseline subtraction using first baseline_num samples.
%
% Inputs / 输入参数:
%   file_name      (char/string) - Path to .wfm file
%   'baseline_num' (int, 500)    - Leading sample count for DC baseline subtraction
%   'osc_type'     (int, 2)      - 1 = DPOx series (16B frame gap), 2 = MSO series (internum gap)
%   'is_shift'     (int, 0)      - Optional trigger-alignment flag
%   'trig_voltage' (double, 0)   - Trigger threshold when is_shift == 1
%
% Outputs / 输出参数:
%   voltage_osc    (pulse_num x pulse_length double) - Baseline-corrected pulse matrix (V)
%   time_osc       (1 x pulse_length double)         - Time axis (ns)
%   sampling_rate  (double)                          - Effective sampling rate (Hz)
%   pulse_length   (int)                             - Samples per waveform frame
%   pulse_num      (int)                             - Total captured FastFrame pulses (N + 1)
% =========================================================================
    % Function: this function is used to retrieve the captured pulses from an oscilloscope
    % Input: file_name: file name in string format
	%        'baseline_num': default 500, used in baseline correction
    %        'osc_type': default 1, represent DPOx, else 2, denotes MSO
    % Output: voltage_osc: a Matrix, pulse_length * pulse_num
	%         sampling_rate: sampling rate
    %         pulse_length: number of samples in a pulse
    %         pulse_num: number of pulses in a file
	%
    
    p = inputParser;
    addParameter(p, 'baseline_num', 500);
    addParameter(p, 'osc_type', 2);
    addParameter(p, 'is_shift', 0);
	addParameter(p, 'trig_voltage', 0);
    parse(p, varargin{:});
    
    baseline_num = p.Results.baseline_num;
	osc_type = p.Results.osc_type;
    is_shift = p.Results.is_shift;
	trig_voltage = p.Results.trig_voltage;
	
    fid = fopen(file_name);

    %-------Waveform static file information-----------%
    descript.ByteOrder = fread(fid, 1, 'ushort');
    descript.VersionNum = fread(fid, 8, '*char')';
    if ~any(strcmp(descript.VersionNum,{':WFM#003'}))       
        fclose(fid);
        error('Not WFM#3!');
    end
    descript.NumDigitsInByteCount = fread(fid, 1, 'char');
    descript.NumBytesToEOF = fread(fid, 1, 'long');
    descript.NumBytesPerPoint = fread(fid, 1, 'char');
    descript.ByteOffsetToCurveBuffer = fread(fid, 1, 'long');
    xx = fread(fid, 52, 'uchar');
    descript.N = fread(fid, 1, 'ulong');
    descript.HeaderSize = fread(fid, 1, 'ushort');
	
    pulse_num = descript.N + 1;
    
    if ftell(fid) ~= 78                                       
       fclose(fid);
       error('Static information reading error!')
    end

    %-----WFM header-----%
    descript.SetType = fread(fid, 1, 'int');
    descript.WfmCnt = fread(fid, 1, 'ulong');
    xx = fread(fid, 36, 'uchar');
    descript.DataType = fread(fid, 1, 'int');
    xx = fread(fid, 42, 'uchar');
    if ftell(fid) ~= 168                                       
       fclose(fid);
       error('Header reading error!')
    end

    %-----Explicit Dimension 1/2. Info of vertical axis-----%
    s = [];

    s.DimScale              = fread(fid, 1,'double');%
    s.DimOffset             = fread(fid, 1,'double');%
    s.DimSize               = fread(fid, 1,'ulong' );%
    s.Units                 = fread(fid,20,'uchar' );%
    s.DimExtentMin          = fread(fid, 1,'double');%
    s.DimExtentMax          = fread(fid, 1,'double');%
    s.DimResolution         = fread(fid, 1,'double');%
    s.DimRefPoint           = fread(fid, 1,'double');%
    s.Format                = fread(fid, 1,'int'   );%
    s.StorageType           = fread(fid, 1,'int'   );%
    xx                      = fread(fid,20,'uchar' );%
    s.UserScale             = fread(fid, 1,'double');%
    s.UserUnits             = fread(fid,20,'uchar' );%
    s.UserOffset            = fread(fid, 1,'double');%
    s.PointDensity          = fread(fid, 1,'double');%
    s.HRef                  = fread(fid, 1,'double');%
    s.TrigDelay             = fread(fid, 1,'double');%
	
    descript.ExplicitDimension = s;
    xx = fread(fid, 160, 'uchar');
    if ftell(fid) ~= 488                                       
       fclose(fid);
       error('Explicit dimension reading error!')
    end
    
    %-----Implicit Dimension 1/2. Info of horizontal axis-----%
    s = [];

    s.DimScale              = fread(fid, 1,'double');
    s.DimOffset             = fread(fid, 1,'double');
    s.DimSize               = fread(fid, 1,'ulong' );
    s.Units                 = fread(fid,20,'*char' )';
    xx                      = fread(fid,16,'uchar' ); 
    s.DimResolution         = fread(fid, 1,'double');
    xx                      = fread(fid,12,'uchar' ); 
    s.UserScale             = fread(fid, 1,'double');
    s.UserUnits             = fread(fid,20,'uchar' );
    s.UserOffset            = fread(fid, 1,'double');
    s.PointDensity          = fread(fid, 1,'double');
    s.HRef                  = fread(fid, 1,'double');
    s.TrigDelay             = fread(fid, 1,'double');
    
    descript.ImplicitDimension = s;
    xx = fread(fid, 134, 'uchar');
    if ftell(fid) <= 760                                       
        xx = fread(fid, 760 - ftell(fid), 'uchar');
    else    
        fclose(fid);
        error('Implicit dimension reading error!')     
    end

    %-----Time Base 1/2 Information-----%
    s = [];
    for n = 1:2
        s.RealPointSpacing      = fread(fid, 1,'ulong' );
        s.Sweep                 = fread(fid, 1,'int'   );
        s.TypeOfBase            = fread(fid, 1,'int'   );
        descript.TimeBase(n) = s;
    end

    %-----WFM Update Spec-----%
    xx                          = fread(fid,24,'uchar'); 

    %-----WFM Curve Information-----%
    xx                          = fread(fid,10,'uchar'); 
    PrechargeStartOffset        = fread(fid, 1,'ulong');
    DataStartOffset             = fread(fid, 1,'ulong');
    PostchargeStartOffset       = fread(fid, 1,'ulong');
    PostchargeStopOffset        = fread(fid, 1,'ulong');
    EndOfCurveBufferOffset      = fread(fid, 1,'ulong');
    internum = EndOfCurveBufferOffset - PostchargeStartOffset;

    %-----FastFrame Frames-----%
    xx = fread(fid, 54 * descript.N, 'uchar');

    %-----Curve Buffer-----%  
    descript.CurveSizeInBytes = PostchargeStartOffset - DataStartOffset;
    descript.CurveSize        = descript.CurveSizeInBytes / descript.NumBytesPerPoint;
	
    pulse_length = descript.CurveSize;
	
    xx = fread(fid,DataStartOffset - 16,'uchar'); 

    %-----The time sequence for each file. ns in unit----%
    time = descript.ImplicitDimension(1,1).DimOffset + descript.ImplicitDimension(1,1).DimScale*(0:descript.CurveSize-1);
    time_osc = time * 1e9; %ns
	sampling_rate = 1/(time(2) - time(1));
	
    voltage_osc = zeros(pulse_num, pulse_length);
	
    %-----For each pulse-----%
    for n = 1: pulse_num
	    %-----For DPO7x: 16; For MSO5x: internum-----%
        if osc_type == 1
            xx = fread(fid, 16, 'uchar');
        elseif osc_type == 2
            xx = fread(fid, internum, 'uchar');
        end
        
        switch descript.NumBytesPerPoint
            case 1
                descript.CurveData = fread(fid, descript.CurveSize, '*int8');
            case 2
                descript.CurveData = fread(fid, descript.CurveSize, '*int16');
        end
		
        if osc_type == 1
            xx = fread(fid, 16, 'uchar');
        elseif osc_type == 2
            xx = fread(fid, internum, 'uchar');
        end
         
		%-----The voltage sequence for each pulse-----%
        voltage = descript.ExplicitDimension(1,1).DimOffset + (descript.ExplicitDimension(1,1).DimScale)*double(descript.CurveData);      
		
		%-----The average voltage in baseline for each pulse-----%  
		baseline_voltage = mean(voltage(1: baseline_num));		
        %-----The corrected voltage seqence-----%
        voltage = voltage - baseline_voltage;
		
		if is_shift == 1
            voltage = pulse_shift(voltage, trig_voltage);
		end
		voltage_osc(n, :) = voltage;
    end
     fclose(fid);
end
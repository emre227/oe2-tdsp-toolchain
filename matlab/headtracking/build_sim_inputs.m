function [ds_L, ds_R, HRIRS, n_directions, stopTime, t] = build_sim_inputs(fs, fs_imu, fs_hrir, audiofile,gyro_csv, accel_csv, hrirfile, repoRoot)
% import datacontainer header
Simulink.importExternalCTypes(fullfile(repoRoot, 'tdsp_data_container', 'tdsp_data_container.h'));

% audio file
[audio_in, f_audio] = audioread(audiofile);
% stereo to mono
if ismatrix(audio_in)
    audio_in = mean(audio_in,2);
end


if (f_audio ~= fs)
    [r, s] =rat(fs/f_audio);
    audio_in = resample(audio_in, r,s);
end

%hrirs
hrtf = load(fullfile(repoRoot,"matlab", "HRIRS", hrirfile));
hrir_r = hrtf.irR';
hrir_l = hrtf.irL';
if (fs_hrir ~= fs)
    [p,q] = rat(fs/fs_hrir);
    hrir_r = resample(hrir_r,p,q);
    hrir_l = resample(hrir_l,p,q);
end
HRIRS = cat(3,hrir_r, hrir_l);

%normalize
H     = fft(HRIRS, 1024, 1);
g_max = max(abs(H(:)));
HRIRS = HRIRS / g_max;
fprintf('HRIR-Normierung: %.2f dB\n', -20*log10(g_max));

n_directions = size(HRIRS,2);

% imu data
gyro_tab = readtable(fullfile(repoRoot, "matlab", "IMU measurements", gyro_csv));
accel_tab = readtable(fullfile(repoRoot, "matlab", "IMU measurements", accel_csv));
gyro_data = table2array(gyro_tab);
accel_data = table2array(accel_tab);

[~,accel_start] =  min(abs(accel_data(:,1) - gyro_data(1,1)));  % accel starts 1 step before gyro in meas
len_accel = size(accel_data,1) - accel_start +1;
len_gyro = size(gyro_data,1);

N = min(len_gyro, len_accel);
accel = [accel_data(accel_start:(N-1 + accel_start), 2:4)];
gyro  = [gyro_data(1:N, 2:4)];

accel = int32(round(accel * 2^16)); % data format that the tdsp gets from the host µc
gyro =  int32(round(gyro * 2^16)); 

% shorten audio to imu meas duration
ts_us = gyro_data(1:N, 1);
ts_rel_us = ts_us - ts_us(1);
imu_meas_duration =  ts_rel_us(end) * 1e-6;
%N_audio  = min(round(imu_meas_duration * fs), length(audio_in));
N_audio = round(imu_meas_duration * fs);
if length(audio_in) < N_audio
    audio_in = repmat(audio_in, ceil(N_audio / length(audio_in)), 1);
end
audio_in = int16(audio_in(1:N_audio) * 32767);
t = (0:N_audio-1)' / fs;
imu_time_us = uint32(ts_rel_us + 1e6/fs_imu);

t_us = t * 1e6;
k = interp1(ts_rel_us, (1:N)', t_us, 'previous');

accel_fs = accel(k,:);
gyro_fs = gyro(k,:);
imu_time_us_fs = imu_time_us(k);

% data container
data_container_R = Simulink.Bus.createMATLABStruct('tdsp_data_container');

elements = (fieldnames(data_container_R));

for n = 1:size(elements,1)
    
   data_container_R.(elements{n}) = zeros(N_audio, 1, 'like',data_container_R.(elements{n}));
   
   data_container_R.(elements{n}) = timeseries(data_container_R.(elements{n}) , t);
end

data_container_R.imu_x_acc.Data(:,:) = accel_fs(:,1);
data_container_R.imu_y_acc.Data(:,:) = accel_fs(:,2);
data_container_R.imu_z_acc.Data(:,:) = accel_fs(:,3);
data_container_R.imu_x_gyro.Data(:,:) = gyro_fs(:,1);
data_container_R.imu_y_gyro.Data(:,:) = gyro_fs(:,2);
data_container_R.imu_z_gyro.Data(:,:) = gyro_fs(:,3);
data_container_R.imu_time_us.Data(:,:) = imu_time_us_fs;
data_container_L = data_container_R;
data_container_L.channel_select.Data(:) = uint32(1);


audio_in = timeseries(audio_in,t);
SimDataSet_R = Simulink.SimulationData.Dataset;
SimDataSet_L = Simulink.SimulationData.Dataset;
SimDataSet_R.Name = 'SimDataSet_R';
SimDataSet_L.Name = 'SimDataSet_L';

SimDataSet_R = addElement(SimDataSet_R, audio_in, 'audio_in');
SimDataSet_R = addElement(SimDataSet_R, data_container_R, 'data_container_R');

SimDataSet_L = addElement(SimDataSet_L, audio_in, 'audio_in');
SimDataSet_L = addElement(SimDataSet_L, data_container_L, 'data_container_L');

ds_L = SimDataSet_L;
ds_R = SimDataSet_R;
stopTime = sprintf('%d/%d', N_audio-1, fs);
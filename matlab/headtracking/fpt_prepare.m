%% Clear
clear;
clc;
%% Paths
repoRoot = fileparts(fileparts(fileparts(which('sim_script.m'))));

%% Model params, sim inputs
cf_alpha = 0.99; 

fs = 48000; % isr on tdsp
fs_imu = 50; % set in oe2 app before recording
fs_hrir = 44100; %cipic
fs_ht = 2*fs_imu; % sample time of headtracking task in model
audiofile = "C:\Program Files\MATLAB\R2025a\toolbox\dsp\dsp\samples\RockGuitar.wav";
gyro_csv_rot =  "full rotation\OpenEarable-0427-R-GYROSCOPE(1).csv";
accel_csv_rot = "full rotation\OpenEarable-0427-R-ACCELEROMETER(1).csv";
gyro_csv_rand =  "random\OpenEarable-0427-R-GYROSCOPE.csv";
accel_csv_rand = "random\OpenEarable-0427-R-ACCELEROMETER.csv";

hrirfile = "hrir_cipic_17_horizontal.mat";

[SimDataSet_L_1, ~, HRIRS, n_directions, stopTime1, t1] = build_sim_inputs(fs,fs_imu,fs_hrir,audiofile,gyro_csv_rot,accel_csv_rot, hrirfile,repoRoot);
[SimDataSet_L_2, ~, ~, ~, stopTime2, t2] = build_sim_inputs(fs,fs_imu,fs_hrir,audiofile,gyro_csv_rand,accel_csv_rand, hrirfile,repoRoot);


%% swap audio for white  + pink noise

SimDataSet_L_1 = add_noise(SimDataSet_L_1,42);
SimDataSet_L_2 = add_noise(SimDataSet_L_2,42);

%%
mdl = 'tdsp_model_wrapper';
load_system(mdl);
hr  = [mdl '/HRIR_SELECTION_AND_FILTERING'];
set_param([mdl '/audio_in'],       'LockScale', 'on', 'PortDimensions', '1');
set_param([mdl '/data_container'], 'LockScale', 'on');
set_param([mdl '/audio_out'],      'LockScale', 'on');
set_param([hr  '/audio_in'],       'LockScale', 'on');
set_param([hr  '/channel_select'], 'LockScale', 'on');
set_param([hr  '/audio_out'],      'LockScale', 'on');
set_param(mdl, 'MinMaxOverflowArchiveMode', 'Overwrite');
save_system(mdl);

%%
simIn(1) = Simulink.SimulationInput(mdl);
simIn(1) = setExternalInput(simIn(1), SimDataSet_L_1);
simIn(1) = setModelParameter(simIn(1), 'StopTime', stopTime1);
simIn(2) = Simulink.SimulationInput(mdl);
simIn(2) = setExternalInput(simIn(2), SimDataSet_L_2);
simIn(2) = setModelParameter(simIn(2), 'StopTime', stopTime2);

%% noise func
%1/2 white noise, 1/2 pink noise
function ds = add_noise(ds, seed)
ts = ds.getElement(1);
n  = ts.Length;  n1 = floor(n/2);
rng(seed);
w = dsp.ColoredNoise(0, n1, 1);    wn = w();  wn = wn / max(abs(wn));
p = dsp.ColoredNoise(1, n-n1, 1);  pn = p();  pn = pn / max(abs(pn));
ts.Data = int16(0.9 * 32767 * [wn; pn]);
ds = ds.setElement(1, ts);
end

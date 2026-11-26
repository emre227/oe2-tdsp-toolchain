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
%%
w = [0.01 0.1 1 5 20 50];
d = [0.8 -0.5 0.33]/norm([0.8 -0.5 0.33]);
for k = 1:numel(w)
    g  = w(k)*d;
    dq = double(fcn_fixpt(g(1), g(2), g(3), 0.02));
    fprintf('|w|=%5.2f  dq(1)=%.5f  ref=%.5f  |dq|=%.5f\n', ...
            w(k), dq(1), cos(w(k)*0.02/2), norm(dq));
end

fm = fimath('RoundingMethod','Nearest','OverflowAction','Saturate', ...
            'ProductMode','FullPrecision','SumMode','FullPrecision');
w = logspace(-3, log10(60), 300);  err = zeros(size(w));
for k = 1:numel(w)
    g = fi(w(k)/sqrt(3), 1, 32, 25, fm);
    u = g^2 + g^2 + g^2;
    err(k) = double(cordicsqrt(u))/sqrt(double(u)) - 1;
end
semilogx(w, err), grid on

%%
clear dq_mex
fiaccel fcn_fixpt -args {0,0,0,0} -o dq_mex

rng(1); N = 2000; e = zeros(N,2); dt = 0.02;
for k = 1:N
    g   = (rand(1,3)*2-1) * 25 * 10^(-2*rand);
    th  = norm(g)*dt;
    ref = [cos(th/2), g/norm(g)*sin(th/2)];
    e(k,1) = max(abs(double(fcn_fixpt(g(1),g(2),g(3),dt))' - ref));
    e(k,2) = max(abs(double(dq_mex(g(1),g(2),g(3),dt))'   - ref));
end
max(e)      % [interpretiert  kompiliert]
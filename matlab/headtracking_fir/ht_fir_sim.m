%% Simulation script for HRIR filtering(fir) + headtracking model
%% Clear
clear;
clc;
%% Paths
filepath = which('ht_fir_sim.m');
repoRoot = fileparts(fileparts(fileparts(filepath)));
addpath(fullfile(repoRoot, 'matlab', 'common'));
%% Model params, sim inputs

cf_alpha = 0.99; 

fs = 48000; % isr on tdsp
fs_imu = 50; % set in oe2 app before recording
fs_hrir = 44100; %cipic
fs_ht = 2*fs_imu; % sample time of headtracking task in model
audiofile = "C:\Program Files\MATLAB\R2025a\toolbox\dsp\dsp\samples\RockGuitar.wav";
gyro_csv =  "full rotation\OpenEarable-0427-R-GYROSCOPE(1).csv";
accel_csv = "full rotation\OpenEarable-0427-R-ACCELEROMETER(1).csv";
hrirfile = "hrir_cipic_17_horizontal.mat";
%hrirs
HRIRS = load_hrirs(fs, fs_hrir, hrirfile, repoRoot);
n_directions = size(HRIRS,2);

[SimDataSet_L, SimDataSet_R, stopTime, t] = build_sim_inputs(fs,fs_imu,audiofile,gyro_csv,accel_csv,repoRoot);


%% Sim
mdl      = 'tdsp_model_wrapper';

simIn(1) = Simulink.SimulationInput(mdl);
simIn(1) = setExternalInput(simIn(1), SimDataSet_L);
simIn(1) = setModelParameter(simIn(1), ...
              'StopTime',      stopTime, ...
              'SignalLogging', 'on', ...
              'SaveOutput',    'on');

simIn(2) = Simulink.SimulationInput(mdl);
simIn(2) = setExternalInput(simIn(2), SimDataSet_R);
simIn(2) = setModelParameter(simIn(2), ...
              'StopTime',      stopTime, ...
              'SignalLogging', 'on', ...
              'SaveOutput',    'on');

out = sim(simIn);

for i = 1:numel(out)
    if ~isempty(out(i).ErrorMessage), error(out(i).ErrorMessage); end
end


%% Results
% Audio (yout): L = Lauf 1, R = Lauf 2
yL = double(out(1).yout{1}.Values.Data) / 32768;
yR = double(out(2).yout{1}.Values.Data) / 32768;


logs  = out(1).logsout;
get_ts = @(name) double_ts(logs.getElement(name).Values);

ts_q     = get_ts('q');
ts_th    = get_ts('theta_z');
ts_psi0  = get_ts('psi0');
ts_idx   = get_ts('idx');

q  = squeeze(ts_q.Data);       % 4 x K
tq = ts_q.Time;

%% Plots
figure('Name','Headtracking');
tiledlayout(2,1);
nexttile; plot(ts_th.Time, rad2deg(unwrap(squeeze(ts_th.Data)))); hold on;
          plot(ts_psi0.Time, rad2deg(squeeze(ts_psi0.Data)), '--'); ylabel('\theta_z / \psi_0 [°]');
nexttile; stairs(ts_idx.Time, squeeze(ts_idx.Data)); ylabel('idx'); xlabel('t [s]');

%% Playback: Audio + Animation
t_run = ts_psi0.Time(find(squeeze(ts_psi0.Data) ~= 0, 1));
k0    = find(tq >= t_run, 1);
q0    = q(:,k0);
q0inv = [q0(1); -q0(2:4)];

fig = figure('Name','Pose');
ax  = axes(fig);
pp  = poseplot(ax, quaternion([1 0 0 0]), "ENU");
xlabel('X'); ylabel('Y'); zlabel('Z'); view(ax, -90, 90);

player = audioplayer([yL yR], fs);
play(player);
while isplaying(player) && isvalid(fig)
    t_now = (player.CurrentSample - 1) / fs;
    k = find(tq <= t_now, 1, 'last');
    if ~isempty(k)
        q_rel = quaternion_mult(q(:,k), q0inv);
        set(pp, 'Orientation', quaternion(q_rel'));
        title(ax, sprintf('t = %.1f s', t_now));
    end
    drawnow limitrate;
end
stop(player);
%%
function ts = double_ts(ts)
    ts = timeseries(double(ts.Data), ts.Time);
end

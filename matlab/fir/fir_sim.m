%% Simulation script for FIR model
%% Clear
clear;
clc;
%% Paths
repoRoot = fileparts(fileparts(fileparts(which('fir_sim.m'))));
addpath(fullfile(repoRoot, 'matlab', 'common'));
%% Model params, sim inputs

fs = 48000; % isr on tdsp
fs_hrir = 44100; %cipic
audiofile = "C:\Program Files\MATLAB\R2025a\toolbox\dsp\dsp\samples\RockGuitar.wav";
hrirfile = "HRIR-cipic_subject_021-200koeff-280_0.mat";

[SimDataSet_L, SimDataSet_R, stopTime, t] = build_sim_inputs(fs, [], audiofile, "", "", repoRoot);
stopTime = "10";
%hrir
hrir = load(fullfile(repoRoot,"matlab","data","HRIRS",hrirfile));
hrir_r = hrir.hrirR(:);
hrir_l = hrir.hrirL(:);
if fs_hrir ~= fs
    [p,q]  = rat(fs/fs_hrir);
    hrir_r = resample(hrir_r,p,q);
    hrir_l = resample(hrir_l,p,q);
end
HRIR = [hrir_r , hrir_l];
H = fft(HRIR,1024,1);
HRIR = HRIR / max(abs(H(:)));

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

%% Audio Playback
yL = double(squeeze(out(1).yout{1}.Values.Data)) / 32768;
yR = double(squeeze(out(2).yout{1}.Values.Data)) / 32768;
playblocking(audioplayer([yL yR], fs));

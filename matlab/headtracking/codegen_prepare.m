%% Clear
clear;
clc;
%% Paths
repoRoot = fileparts(fileparts(fileparts(which('codegen_prepare'))));
%% Import to Simulink tdsp_data_container data type
Simulink.importExternalCTypes(fullfile(repoRoot, 'tdsp_data_container', 'tdsp_data_container.h'));

%% Build folder
Simulink.fileGenControl('set', ...
    'CodeGenFolder', fullfile(repoRoot, 'build', 'codegen'), ...
    'CacheFolder',   fullfile(repoRoot, 'build', 'cache'), ...
    'createDir', true);
%% Model parameters

fs = 48000; %tdsp isr hz 
fs_cipic = 44100; %hrir sample rate from cipic database hz

hrtf = load(fullfile(repoRoot,"matlab", "HRIRS", "hrir_cipic_17_horizontal.mat"));
hrir_r = hrtf.irR';
hrir_l = hrtf.irL';
[p,q] = rat(fs/fs_cipic);
hrir_r = resample(hrir_r,p,q);
hrir_l = resample(hrir_l,p,q);
HRIRS = cat(3,hrir_r, hrir_l); % dim: taps x azimuths x 2 (R/L)

cf_alpha = 0.99;
n_directions = size(HRIRS,2);

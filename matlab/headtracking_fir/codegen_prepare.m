%% Clear
clear;
clc;
%% Paths
repoRoot = fileparts(fileparts(fileparts(which('codegen_prepare'))));
%% Import to Simulink tdsp_data_container data type
Simulink.importExternalCTypes(fullfile(repoRoot, 'tdsp_data_container', 'tdsp_data_container.h'));

%% Build folder
Simulink.fileGenControl('set', ...
    'CodeGenFolder', fullfile(repoRoot, 'build', 'ht_fir', 'codegen'), ...
    'CacheFolder',   fullfile(repoRoot, 'build', 'ht_fir', 'cache'), ...
    'createDir', true);
%% Model parameters

fs = 48000; %tdsp isr hz 
fs_cipic = 44100; %hrir sample rate from cipic database hz
fs_imu = 50; % imu runs at 50 hz
fs_ht = 2*fs_imu; % sample time of headtracking task in model
HRIRS = load_hrirs(fs, fs_cipic, "hrir_cipic_17_horizontal.mat", repoRoot);

cf_alpha = 0.99;
n_directions = size(HRIRS,2);

%% Codegen settings
mdl = 'tdsp_model_wrapper';
load_system(mdl);
set_param(mdl, 'SystemTargetFile', 'ert.tlc', ...
    'GenCodeOnly', 'on', ...
    'GenerateReport', 'on');
set_param(mdl, 'ProdHWDeviceType', 'Custom Processor->Custom Processor', ...
    'ProdBitPerChar', 8, 'ProdBitPerShort', 16, 'ProdBitPerInt', 32, ...
    'ProdBitPerLong', 32, 'ProdLongLongMode', 'on', 'ProdBitPerLongLong', 64, ...
    'ProdBitPerPointer', 32, 'ProdBitPerSizeT', 32, 'ProdBitPerPtrDiffT', 32, ...
    'ProdWordSize', 32, 'ProdEndianess', 'LittleEndian', ...
    'ProdIntDivRoundTo', 'Zero', 'ProdShiftRightIntArith', 'on');
save_system(mdl);
%% Build
slbuild(mdl);
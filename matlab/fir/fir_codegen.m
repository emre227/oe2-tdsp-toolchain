%% Codegen script for FIR model
%% Clear
clear;
clc;
%% Paths
repoRoot = fileparts(fileparts(fileparts(which('fir_sim.m'))));
addpath(fullfile(repoRoot, 'matlab', 'common'));
%% Import to Simulink tdsp_data_container data type
Simulink.importExternalCTypes(fullfile(repoRoot, 'tdsp_data_container', 'tdsp_data_container.h'));
%% Build folder
Simulink.fileGenControl('set', ...
    'CodeGenFolder', fullfile(repoRoot, 'build', 'fir', 'codegen'), ...
    'CacheFolder',   fullfile(repoRoot, 'build', 'fir', 'cache'), ...
    'createDir', true);
%% Model params

fs = 48000; % isr on tdsp
fs_hrir = 44100; %cipic
hrirfile = "HRIR-cipic_subject_021-200koeff-280_0.mat";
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
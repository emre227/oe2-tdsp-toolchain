function HRIRS = load_hrirs(fs, fs_hrir, hrirfile, repoRoot)
    hrtf = load(fullfile(repoRoot,"matlab","data","HRIRS",hrirfile));
    hrir_r = hrtf.irR';
    hrir_l = hrtf.irL';
    if fs_hrir ~= fs
        [p,q] = rat(fs/fs_hrir);
        hrir_r = resample(hrir_r,p,q);
        hrir_l = resample(hrir_l,p,q);
    end
    HRIRS = cat(3,hrir_r,hrir_l);   % taps x azimuths x 2 (R/L)
    H = fft(HRIRS,1024,1);
    HRIRS = HRIRS / max(abs(H(:)));
end

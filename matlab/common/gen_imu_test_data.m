%% gen_imu_test_data.m
% Erzeugt imu_test_data.h fuer den ISS-Test von tdsp_model_wrapper.
% Gleiche Aufbereitung wie build_sim_inputs (Accel-Versatz, Q16.16, Zeitstempel).
clear; clc;

repoRoot = fileparts(fileparts(fileparts(which('sim_script.m'))));
outDir   = fullfile(repoRoot, 'tdsp', 'tdsp_iss');     % ggf. anpassen

N        = 60;      % IMU-Samples: 50 INIT + Finalize + einige RUN-Ticks
fs_imu   = 50;
gyro_csv  = "full rotation\OpenEarable-0427-R-GYROSCOPE(1).csv";
accel_csv = "full rotation\OpenEarable-0427-R-ACCELEROMETER(1).csv";

%% IMU-Daten laden (wie build_sim_inputs)
gyro_data  = table2array(readtable(fullfile(repoRoot, "matlab", "IMU measurements", gyro_csv)));
accel_data = table2array(readtable(fullfile(repoRoot, "matlab", "IMU measurements", accel_csv)));
[~, accel_start] = min(abs(accel_data(:,1) - gyro_data(1,1)));

gyro  = int32(round(gyro_data(1:N, 2:4) * 2^16));
accel = int32(round(accel_data(accel_start:accel_start+N-1, 2:4) * 2^16));

ts_us   = gyro_data(1:N, 1);
imu_t   = uint32(ts_us - ts_us(1) + 1e6/fs_imu);

%% Header schreiben
fid = fopen(fullfile(outDir, 'imu_test_data.h'), 'w');
fprintf(fid, '/* generiert von gen_imu_test_data.m am %s */\n', char(datetime('now')));
fprintf(fid, '#ifndef IMU_TEST_DATA_H\n#define IMU_TEST_DATA_H\n#include <stdint.h>\n\n');
fprintf(fid, '#define IMU_N %d\n\n', N);

write_arr(fid, 'int32_t',  'imu_gx', gyro(:,1));
write_arr(fid, 'int32_t',  'imu_gy', gyro(:,2));
write_arr(fid, 'int32_t',  'imu_gz', gyro(:,3));
write_arr(fid, 'int32_t',  'imu_ax', accel(:,1));
write_arr(fid, 'int32_t',  'imu_ay', accel(:,2));
write_arr(fid, 'int32_t',  'imu_az', accel(:,3));
write_arr(fid, 'uint32_t', 'imu_t',  imu_t);

fprintf(fid, '#endif /* IMU_TEST_DATA_H */\n');
fclose(fid);
fprintf('imu_test_data.h geschrieben (%d Samples) nach %s\n', N, outDir);

%% Hilfsfunktion
function write_arr(fid, ctype, name, v)
    fprintf(fid, 'static const %s %s[IMU_N] = {\n', ctype, name);
    fprintf(fid, '    %s\n', strjoin(string(v(:)'), ', '));
    fprintf(fid, '};\n\n');
end
%% Generate Lark-tdsp.c from the tdsp_hw/tdsp_hw_ht build
% Build the project in Xplorer first (Deploy) and then run this script
% after copy the Lark_tdsp.c into the oe2 firmware
%%
%proj = "tdsp_hw";
proj = "tdsp_hw_ht";
%%
repo = fileparts(fileparts(fileparts(which('gen_lark_tdsp_script'))));
elfFile = fullfile(repo, 'tdsp', proj, 'bin', 'hifi3z_lark_RI_2022_10', 'Deploy', proj);
binFile = fullfile(repo, 'output', 'tdsp.bin');
outFile = fullfile(repo, 'output', 'Lark-tdsp.c');

% ELF -> binary image (base 0x5FFF0000)
status = system(sprintf('xt-objcopy -O binary "%s" "%s"', elfFile, binFile));
assert(status == 0, 'xt-objcopy failed');

% address of the data container (host writes IMU data there)
[status, nmOut] = system(sprintf('xt-nm "%s"', elfFile));
assert(status == 0, 'xt-nm failed');
tok = regexp(nmOut, '^([0-9a-fA-F]{8}) \w tdsp_data_container_instance$', 'tokens', 'once', 'lineanchors');
assert(~isempty(tok), 'tdsp_data_container_instance not found in ELF');
containerAddr = hex2dec(tok{1});

fid = fopen(binFile, 'r');
bytes = fread(fid, inf, 'uint8');
fclose(fid);

% image must end before SRAM end (0x60037FFF), otherwise a segment is outside the RAM
assert(numel(bytes) <= hex2dec('48000'), 'tdsp.bin too large (%d bytes)', numel(bytes));

% pad to 32 bit, little endian
nWords = ceil(numel(bytes) / 4);
bytes(end+1 : nWords*4) = 0;
words = typecast(uint8(bytes), 'uint32');

fid = fopen(outFile, 'w');
fprintf(fid, '#include <stdint.h>\n\n');
fprintf(fid, 'const uint32_t tdsp_data_container_addr = 0x%08X;\n\n', containerAddr);
fprintf(fid, 'const uint32_t tdsp_image[%d] = {\n', nWords);
for i = 1:8:nWords
    fprintf(fid, '    ');
    fprintf(fid, '0x%08X, ', words(i:min(i+7, nWords)));
    fprintf(fid, '\n');
end
fprintf(fid, '};\n');
fclose(fid);

fprintf('Generated Lark_tdsp.c\n');
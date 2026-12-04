"""Pack selected 24 kHz mono WAVs using Python 3.12 IMA ADPCM."""
import audioop
import pathlib
import sys
import wave
import zlib

source = pathlib.Path(sys.argv[1])
bank = bytearray()
entries = []
for name in 'A desk C night hello pop enter back open page prev wish dry pet sweep ding'.split():
    with wave.open(str(source / (name + '.wav'))) as w:
        assert w.getparams()[:3] == (1, 2, 24000)
        pcm = w.readframes(w.getnframes())
    if name == 'wish':
        # Keep the page turn audible before the closing greeting.
        with wave.open(str(source / 'page.wav')) as page:
            pcm = page.readframes(page.getnframes()) + pcm
    if name == 'dry':
        # Align the first bite to the button and add the selected star after the hum.
        with wave.open(str(source / 'ding.wav')) as w:
            bell = audioop.mul(w.readframes(w.getnframes()), 2, .28)
        i = round((2.64-.37)*24000)*2
        pcm = pcm.ljust(i+len(bell), b'\0')
        pcm = (pcm[:i]+audioop.add(pcm[i:i+len(bell)],bell,2))[1920:]
    if len(pcm)%4:
        pcm += bytes(2)
    data,_ = audioop.lin2adpcm(pcm,2,None)
    decoded,_ = audioop.adpcm2lin(data,2,None)
    assert len(decoded)==len(pcm) and audioop.rms(decoded,2)>100
    entries.append(f'    [S_{name}] = {{{len(bank)}, {len(data)*2}}},')
    bank.extend(data)
assert len(bank)<=0x300000
pathlib.Path('main/sound.bin').write_bytes(bank)
pathlib.Path('main/sound_bank.h').write_text(
    f'#define BANK_BYTES {len(bank)}u\n#define BANK_CRC 0x{zlib.crc32(bank):08x}u\n'
    'static const struct {unsigned offset, samples;} clips[S_COUNT] = {\n'
    +'\n'.join(entries)+'\n};\n')
print(len(bank))

#define BANK_BYTES 1823306u
#define BANK_CRC 0xc1e14e2bu
static const struct {unsigned offset, samples;} clips[S_COUNT] = {
    [S_A] = {0, 720000},
    [S_desk] = {360000, 700542},
    [S_C] = {710271, 617144},
    [S_night] = {1018843, 1234286},
    [S_hello] = {1635986, 39600},
    [S_pop] = {1655786, 3840},
    [S_enter] = {1657706, 12960},
    [S_back] = {1664186, 16800},
    [S_open] = {1672586, 20640},
    [S_page] = {1682906, 13680},
    [S_prev] = {1689746, 13680},
    [S_wish] = {1696586, 126480},
    [S_dry] = {1759826, 68400},
    [S_pet] = {1794026, 23280},
    [S_sweep] = {1805666, 20400},
    [S_ding] = {1815866, 14880},
};

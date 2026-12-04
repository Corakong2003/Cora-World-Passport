#include "sound.h"
int music(const World *w) {
    if (w->view == COVER) return S_A;
    if (w->view != PET) return OFF;
    switch (w->phase) {
        case WORK: return S_desk;
        case PLAY: return S_C;
        case REST: return S_night;
        default: return OFF;
    }
}
int cue(const World *a, const World *b, int key) {
    if (a->view != b->view) {
        switch (b->view) {
            case COVER: return S_back;
            case LETTER: return S_open;
            case PET: return S_enter;
            default: return OFF;
        }
    }
    if (b->view == COVER && a->choice != b->choice) return S_pop;
    if (b->view == LETTER && a->page != b->page) {
        if (b->page == 3) return S_wish;
        return key == 0 ? S_prev : S_page;
    }
    if (b->view != PET || b->phase == REST || b->phase == UNKNOWN) return OFF;
    if (a->action != b->action) return S_pop;
    if (key != 2 || a->effect == b->effect) return OFF;
    switch (b->effect) {
        case EAT: return S_dry;
        case JOY: return S_pet;
        case CLEANED: return S_sweep;
        case EMPTY: return S_ding;
        default: return OFF;
    }
}

#include "core1/n_synth.h"

// alLink
void audio_insertLinkAfter(ALLink *element, ALLink *after) {
    element->next = after->next;
    element->prev = after;
    if (after->next) {
        after->next->prev = element;
    }
    after->next = element;
}

// alUnlink
void audio_removeLink(ALLink *element) {
    if (element->next) {
        element->next->prev = element->prev;
    }
    if (element->prev) {
        element->prev->next = element->next;
    }
}

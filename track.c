#include "synth.h"


int main() {
    SynthEngine my_synth = { .master_freq = 0, .t = 0, .running = 1 };

    // --- BLOCK 1: Deep Sub (Sine) ---
    my_synth.voices[0] = (Voice){ .freq_ratio = 0.5, .volume = 0.4, .wave = wave_sine, .enabled = 1 };

    // --- BLOCK 2: Crunchy Lead (Saw) ---
    my_synth.voices[1] = (Voice){ .freq_ratio = 1.0, .volume = 0.3, .wave = wave_saw, .enabled = 1 };

    // --- BLOCK 3: High Sparkle (Square) ---
    my_synth.voices[2] = (Voice){ .freq_ratio = 2.0, .volume = 0.1, .wave = wave_square, .enabled = 1 };


    my_synth.voices[3] = (Voice){.freq_ratio = 3.0 , .volume = 0.5, .wave = wave_tri, .enabled = 1};
    my_synth.master_freq = NOTE_C4;
    pthread_t tid;
    pthread_create(&tid, NULL, synth_thread, &my_synth);

    printf("Synth Engine Loaded. Use code to change my_synth.master_freq!\n");

    // Example: Play a simple C Major Arpeggio
    float scale[] = {NOTE_A2, NOTE_A3, NOTE_A5, NOTE_C2, NOTE_AS4,NOTE_CS4,NOTE_FS4}; 
    int note_count = sizeof(scale) / sizeof(scale[0]);
    for(int i = 0; i < note_count; i++) {
        my_synth.master_freq = scale[i];
        usleep(1000000); // Play each note for 0.5s
    }

    my_synth.running = 0;
    pthread_join(tid, NULL);
    return 0;
}
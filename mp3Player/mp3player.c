#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <dirent.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

#define MAX_FILES 256

// --- Globale Variablen ---
char *playlist[MAX_FILES];
int playlist_size = 0;
int current_index = 0;

int running = 1;
int paused = 0;
int next_track = 0;
int prev_track = 0;

// --- Mutex für Thread-Sync ---
pthread_mutex_t lock;

// --- Check if .mp3 ---
int is_mp3_file(const char *filename) {
    const char *dot = strrchr(filename, '.');
    return (dot && strcasecmp(dot, ".mp3") == 0);
}

// --- Playlist aus Ordner laden ---
void load_mp3_folder(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) {
        printf("❌ Ordner nicht gefunden: %s\n", path);
        exit(1);
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (is_mp3_file(entry->d_name)) {
            playlist[playlist_size] = malloc(256);
            snprintf(playlist[playlist_size], 256, "%s/%s", path, entry->d_name);
            playlist_size++;
        }
    }
    closedir(dir);

    if (playlist_size == 0) {
        printf("❌ Keine MP3-Dateien im Ordner!\n");
        exit(1);
    }
}

// ======================================================
// THREAD 1 → MUSIC PLAYER
// ======================================================
void *music_thread(void *arg) {
    Mix_Music *music = NULL;

    while (running) {

        pthread_mutex_lock(&lock);

        if (next_track) {
            next_track = 0;
            current_index = (current_index + 1) % playlist_size;
        }

        if (prev_track) {
            prev_track = 0;
            current_index = (current_index - 1 + playlist_size) % playlist_size;
        }

        if (!paused && !Mix_PlayingMusic()) {
            if (music) Mix_FreeMusic(music);

            printf("▶️ Spiele: %s\n", playlist[current_index]);
            music = Mix_LoadMUS(playlist[current_index]);

            if (!music) {
                printf("❌ Fehler beim Laden: %s\n", Mix_GetError());
            } else {
                Mix_PlayMusic(music, 1);
            }
        }

        if (paused && Mix_PlayingMusic()) Mix_PauseMusic();
        if (!paused && Mix_PausedMusic()) Mix_ResumeMusic();

        pthread_mutex_unlock(&lock);

        SDL_Delay(100);
    }

    if (music) Mix_FreeMusic(music);
    return NULL;
}

// ======================================================
// THREAD 2 → USER INPUT
// ======================================================
void *input_thread(void *arg) {
    while (running) {
        printf("\nCommands: [p]=Pause/Play | [n]=Next | [b]=Back | [l]=Liste | [q]=Quit\n> ");

        char c = getchar();
        getchar(); // newline entfernen

        pthread_mutex_lock(&lock);

        switch (c) {
            case 'p':
                paused = !paused;
                printf(paused ? "⏸ Pausiert\n" : "▶️ Weiter\n");
                break;

            case 'n':
                next_track = 1;
                Mix_HaltMusic();
                break;

            case 'b':
                prev_track = 1;
                Mix_HaltMusic();
                break;

            case 'l':
                printf("\n📜 Playlist:\n");
                for (int i = 0; i < playlist_size; i++)
                    printf("%d: %s%s\n", i, playlist[i], (i == current_index ? "  ⬅️ (aktuell)" : ""));
                break;

            case 'q':
                running = 0;
                Mix_HaltMusic();
                break;
        }

        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

// ======================================================
// MAIN
// ======================================================
int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <mp3-folder>\n", argv[0]);
        return 1;
    }

    load_mp3_folder(argv[1]);

    SDL_Init(SDL_INIT_AUDIO);
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

    pthread_mutex_init(&lock, NULL);

    pthread_t t_music, t_input;

    pthread_create(&t_music, NULL, music_thread, NULL);
    pthread_create(&t_input, NULL, input_thread, NULL);

    pthread_join(t_music, NULL);
    pthread_join(t_input, NULL);

    Mix_CloseAudio();
    SDL_Quit();

    for (int i = 0; i < playlist_size; i++)
        free(playlist[i]);

    return 0;
}


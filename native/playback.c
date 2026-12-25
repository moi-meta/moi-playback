#include "playback.h"

static SDL_Window *window;
static SDL_SpinLock lock;
static bool choosing, fullscreen;
static const MoiPlaybackV1 *backend;
static char **files, *last;
static int cursor;

// SDL may deliver the result on a platform thread. Copy it before
// returning and let the Scheme event loop drain the selection.
static void SDLCALL chosen(void *unused, const char *const *list, int filter) {
    (void)unused; (void)filter;
    int count = 0;
    while (list && list[count]) ++count;
    char **copy = SDL_calloc(count + 1, sizeof(char *));
    if (copy) {
        for (int i = 0; i < count; ++i)
            if (!(copy[i] = SDL_strdup(list[i]))) break;
    }
    SDL_LockSpinlock(&lock);
    files = copy;
    cursor = 0;
    choosing = false;
    SDL_UnlockSpinlock(&lock);
}
static int pick(int mode) {
    static const SDL_DialogFileFilter filters[] = {
        { "Music and video", "mp3;wav;m4a;aac;flac;ogg;opus;mp4;m4v;mov;mkv;webm;avi;wma;wmv" },
        { "All files", "*" }
    };
    SDL_LockSpinlock(&lock);
    bool start = !choosing && !files;
    if (start) choosing = true;
    SDL_UnlockSpinlock(&lock);
    static const SDL_DialogFileFilter playlist[] = {{"Playlists", "m3u;m3u8"}, {"All files", "*"}};
    static const SDL_DialogFileFilter subtitles[] = {{"Subtitles", "srt;ass;ssa;vtt;sub"}, {"All files", "*"}};
    if (start) {
        if (mode == 4) SDL_ShowOpenFolderDialog(chosen, NULL, window, SDL_GetUserFolder(SDL_FOLDER_MUSIC), false);
        else if (mode == 2) SDL_ShowSaveFileDialog(chosen, NULL, window, playlist, 1, "Playlist.m3u");
        else SDL_ShowOpenFileDialog(chosen, NULL, window,
            mode == 1 ? playlist : mode == 3 ? subtitles : filters, 2, NULL, mode == 0);
    }
    return start;
}
static int moi_player_pick(void) { return pick(0); }
static const char *moi_player_next(void) {
    SDL_LockSpinlock(&lock);
    SDL_free(last);
    last = NULL;
    if (files) {
        last = files[cursor++];
        if (!last) { SDL_free(files); files = NULL; }
    }
    bool pending = choosing;
    SDL_UnlockSpinlock(&lock);
    return pending ? NULL : (last ? last : "");
}

static double moi_player_call(int op, const char *path, double value) {
    if (op == 19) {
#ifdef __ANDROID__
        return moi_player_command(op, "", value);
#else
        return 0;
#endif
    }
    if (op == LOAD || op == STOP) {
        if (backend) backend->close();
#if !defined(MOI_LINUX) && !defined(MOI_MACOS)
        else moi_player_command(STOP, "", 0);
#endif
        backend = op == LOAD ? moi_provider_find("moi.playback", 1, sizeof(MoiPlaybackV1)) : NULL;
        if (backend && (!backend->command || !backend->display || !backend->close)) {
            backend = NULL;
            return 0;
        }
        if (op == STOP) return 1;
    }
#if defined(MOI_LINUX) || defined(MOI_MACOS)
    if (!backend) return 0;
    double (*command)(int, const char *, double) = backend->command;
#else
    double (*command)(int, const char *, double) = backend ? backend->command : moi_player_command;
#endif
    if (op == LOAD && value) {
        char *asset = moi_asset_path(path);
        if (!asset) return 0;
        double result = command(op, asset, value);
        SDL_free(asset);
        return result;
    }
    return command(op, path, value);
}

#ifndef __ANDROID__
float moi_player_gain = 1;
#endif
static void moi_player_light(double value) {
#ifndef __ANDROID__
    moi_player_gain = value < 0 ? 1 : (float)(.1 + 1.8 * SDL_clamp(value, 0, 1));
#else
    moi_player_command(LIGHT, "", value);
#endif
}

static int moi_player_fullscreen(int active) {
    if (fullscreen == (active != 0)) return 1;
    if (!SDL_SetWindowFullscreen(window, active != 0)) return 0;
#ifdef __ANDROID__
    moi_player_command(CINEMA, "", active);
#endif
    if (!active) moi_player_light(-1);
    fullscreen = active != 0;
    return 1;
}

static int moi_player_video(double x, double y, double w, double h) {
    SDL_Renderer *renderer = SDL_GetRenderer(window);
    SDL_FRect box = { (float)x, (float)y, (float)w, (float)h };
    if (backend) return renderer && backend->display(renderer, &box);
#if defined(MOI_LINUX) || defined(MOI_MACOS)
    return 0;
#else
    return renderer && moi_player_display(renderer, &box);
#endif
}

static void moi_playback_close(void) {
    moi_player_fullscreen(0);
    moi_player_call(STOP, "", 0);
    while (moi_player_next() && last) {}
}
static void window_action(int quit) {
    if (quit) {
        SDL_Event event = { .type = SDL_EVENT_QUIT };
        SDL_PushEvent(&event);
    } else {
        SDL_SetWindowAlwaysOnTop(window, !(SDL_GetWindowFlags(window) & SDL_WINDOW_ALWAYS_ON_TOP));
    }
}

#ifdef __ANDROID__
extern int moi_player_resolve(void *, int, int);
#endif

#ifdef __ANDROID__
static int resolve_document(void *buffer, int length, int mode) {
    if (!buffer || length < 0 || mode < MOI_DOCUMENT_RETAIN || mode > MOI_DOCUMENT_FOLDER_RESULT) return 0;
    return moi_player_resolve(buffer, length, mode);
}
#endif

static float playback_gain(void) {
#ifndef __ANDROID__
    return moi_player_gain;
#else
    return 1.0f;
#endif
}

static double extension(int op, const char *text, double value) {
    if (!backend || op <= CINEMA || op == LIGHT) return 0;
    return backend->command(op, text, value);
}

static const MoiPlaybackHostV1 host = {
    .gain = playback_gain, .pick = pick, .window = window_action,
#ifdef __ANDROID__
    .resolve = resolve_document,
#endif
    .extension = extension
};

static void moi_playback_register(SDL_Window *win) {
    window = win;
    moi_plugin_bind("moi_player_window", (void *)window_action);
    moi_plugin_bind("moi_player_pick_mode", (void *)pick);
#ifdef __ANDROID__
    moi_plugin_bind("moi_player_resolve", (void *)moi_player_resolve);
#endif
#define BIND(name) moi_plugin_bind(#name, (void *)name)
    BIND(moi_player_light);
    moi_plugin_bind("moi_player_copy", (void *)SDL_memcpy);
    BIND(moi_player_fullscreen);
    BIND(moi_player_call); BIND(moi_player_pick); BIND(moi_player_next); BIND(moi_player_video);
#undef BIND
}

#ifdef __ANDROID__
static void audio_active(bool foreground) {
    if (!backend) moi_player_command(20, "", foreground ? 1 : 0);
}
#endif

static const MoiProvider providers[] = { MOI_PROVIDER("moi.playback.host", 1, host) };
const MoiPluginV2 moi_moi_playback_plugin = {
    .init = moi_playback_register,
#ifdef __ANDROID__
    .active = audio_active,
#endif
#if !defined(MOI_LINUX) && !defined(MOI_MACOS)
    .reset = moi_player_reset,
#endif
    .close = moi_playback_close,
    .providers = providers, .provider_count = SDL_arraysize(providers)
};

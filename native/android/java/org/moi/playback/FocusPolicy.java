package org.moi.playback;

// UI-thread intent is independent of MediaPlayer's current transport state.
final class FocusPolicy {
    private boolean wanted, foreground = true;
    private float volume = 1;
    boolean ducked;
    boolean request() { return wanted = foreground && volume > 0; }
    void cancel() { wanted = ducked = false; }
    void active(boolean active) { foreground = active; if (!active) cancel(); }
    void volume(float level) { volume = level; if (level == 0) cancel(); }
    float gain() { return volume * (ducked ? .2f : 1f); }
    boolean resume() { ducked = false; return wanted && foreground && volume > 0; }
}

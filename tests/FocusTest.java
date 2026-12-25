package org.moi.playback;

public final class FocusTest {
    public static void main(String[] args) {
        FocusPolicy p = new FocusPolicy();
        assert !p.resume();
        assert p.request() && p.resume();
        p.ducked = true;
        p.volume(.5f);
        assert p.gain() == .1f;
        assert p.resume() && p.gain() == .5f;
        p.cancel();
        assert !p.resume();
        assert p.request();
        p.active(false);
        assert !p.request();
        p.active(true);
        assert !p.resume();
        assert p.request();
        p.volume(0);
        assert !p.resume() && !p.request();
        p.volume(1);
        assert !p.resume();
    }
}

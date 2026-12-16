# moi-playback

Audio and video playback for moi 0.46.0 and later 0.x releases. Windows uses Windows Media Playback and Android uses MediaPlayer. Linux x64 requires a decoder such as [mpv](https://github.com/moi-meta/mpv) 2.2.0. Importing mpv on Windows or Android selects the same decoder there.

```sh
moi add moi-playback@0.1.0
```

```scheme
(import moi-playback:playback)

(defn start [path]
  (and (playback/load-file! path) (playback/play!)))
```

Call on the SDL thread. Use `load-asset!` for a bundled asset. Read `status`, `duration` and `position` during updates. Draw with `video!` and a layout bounds value. Use `pause!`, `seek!` (seconds) and `close!` to manage playback. `choose!` and `selection` use the system picker.

The package provides `moi.playback.host` revision 1 and accepts one `moi.playback` revision 1 provider. The [contract](https://github.com/moi-meta/moi/blob/main/native/include/moi_playback.h) also supports existing ABI 1 decoders. For tags and artwork add [moi-metadata](https://github.com/moi-meta/moi-metadata) separately.

[MIT license](LICENSE).

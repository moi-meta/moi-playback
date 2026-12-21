# moi-playback

Use [moi-playback 0.4.0](https://github.com/moi-meta/moi-playback/tree/v0.4.0) with [moi 0.85](https://github.com/moi-meta/moi/blob/v0.85.0/docs/sdk-upgrades.md). The catalog also admits 1.0.0-rc.1, 1.0.0-rc.2 and stable 1.0.x. For an older SDK, keep [0.3.0](https://github.com/moi-meta/moi-playback/tree/v0.3.0) and its original pins.

Play a local file or a bundled asset. Windows uses Windows Media Playback and Android uses MediaPlayer. On macOS and Linux x64 install [moi-mpv 3.2.2](https://github.com/moi-meta/moi-mpv) and import `moi-mpv:mpv` alongside `moi-playback:playback`. This also selects libmpv on Windows or Android.

**Targets** Windows x64, Linux x64, macOS ARM64 and x64, Android ARM64 and x86-64

The [editor metadata](moi-editor.json) ships with this version. Run `moi deps .` in your project to load it in VS Code and Zed.

## Use in a project

Run from the directory containing `moi.json`.

```sh
moi add moi-playback@0.4.0
```

```scheme
(import moi-playback:playback)

(defn prepare! [path]
  (playback/load-file! path))

(defn start-when-ready! []
  (and (eq? (playback/status) 'paused)
       (playback/play!)))
```

Call `prepare!` on the SDL thread. A true result means the file was accepted for loading. While the initial load is pending, check `playback/status` during updates. Call `start-when-ready!` once when the state reaches `paused`. Stop polling on success or `failed` so that a later user pause stays paused. See the [player lifecycle](https://github.com/moi-meta/moi/blob/main/docs/services.md).

Use `load-asset!` for a bundled asset. Read `status`, `duration` and `position` during updates. Draw with `video!` and a layout bounds value. Use `pause!`, `seek!` (seconds) and `close!` to manage playback. `choose!` and `selection` use the system picker.

The package provides `moi.playback.host` revision 1 and accepts one `moi.playback` revision 1 provider. The [contract](https://github.com/moi-meta/moi/blob/main/platforms/shared/include/moi_playback.h) uses named provider tables on plugin ABI 2. Decoders look up `moi.playback.host` with `moi_provider_find` and the size of `MoiPlaybackHostV1`. For tags and artwork add [moi-metadata](https://github.com/moi-meta/moi-metadata) separately.

[MIT license](LICENSE).

See [Sona](https://github.com/moi-meta/moi/tree/main/examples/sona) for a working example.

## Release probe

From a [moi 0.85.0 or later](https://github.com/moi-meta/moi/blob/main/docs/testing.md#testing-an-app) checkout, run `moi test --suite package-probe --source ../moi-playback`. This builds a temporary release from the local package and runs [the probe](tests/probe/main.moi) with the SDK’s expectations.

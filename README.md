# moi-playback

Play audio and video using platform engines or a decoder provider.

**0.7.0** for moi 2.3.0 · [API reference](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0) · [Registry](https://moi-meta.github.io/moi-registry/?package=moi-playback@0.7.0) · [For moi 1.1](https://github.com/moi-meta/moi-playback/tree/v0.5.0)

Play a local file or a bundled asset. Windows uses Windows Media Playback and Android uses MediaPlayer. On macOS and Linux x64 install [moi-mpv 6.1.0](https://github.com/moi-meta/moi-mpv) and import `moi-mpv:mpv` alongside `moi-playback:playback`. This also selects libmpv on Windows or Android.

**Targets** Windows x64, Linux x64, macOS ARM64 and x64, Android ARM64 and x86-64

The [editor metadata](moi-editor.json) ships with this version. Run `moi deps .` in your project to load it in VS Code and Zed.

## Use in a project

Run from the directory containing `moi.json`.

```sh
moi add moi-playback@0.7.0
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

From a [moi 2.3.0](https://github.com/moi-meta/moi/blob/v2.3.0/docs/testing.md#testing-an-app) checkout, run `moi test --suite package-probe --source ../moi-playback`. This builds a temporary release from the local package and runs [the probe](tests/probe/main.moi) with the SDK’s expectations.

## Public API

Select a call for its parameters, return value, examples and source. For local help use `moi api list moi-playback`.

### `moi-playback`

`(import moi-playback:playback)`

| Call | Purpose |
| --- | --- |
| [`(playback/brightness! level)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/brightness!) | Set playback brightness using a level from 0 to 1. |
| [`(playback/choose!)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/choose!) | Open the platform media picker. Poll `selection` for the result. |
| [`(playback/choose-directory!)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/choose-directory!) | Open a folder picker. Use `directory-selection` to collect the result. |
| [`(playback/close!)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/close!) | Leave fullscreen and release the current media. |
| [`(playback/directory-selection)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/directory-selection) | Collect the result of the folder picker. |
| [`(playback/document-provider?)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/document-provider%3F) | Check whether folder selection uses document grants instead of filesystem paths. |
| [`(playback/duration)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/duration) | Read the length of the current media in seconds. |
| [`(playback/fullscreen! flag)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/fullscreen!) | Request fullscreen with `#t` or restore the window with `#f`. |
| [`(playback/hide-video!)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/hide-video!) | Hide the video surface while keeping the player loaded. |
| [`(playback/load-asset! name)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/load-asset!) | Load bundled media by a relative asset name. Use forward slashes and omit a leading slash. |
| [`(playback/load-file! path)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/load-file!) | Load a filesystem path or a selected Android content URI. Decoding can finish later. |
| [`(playback/pause!)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/pause!) | Pause the current media at its playhead. |
| [`(playback/play!)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/play!) | Start or resume the current media. |
| [`(playback/position)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/position) | Read the current playhead in seconds. |
| [`(playback/seek! seconds)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/seek!) | Seek to an absolute position in seconds, from 0 to 2147483. For drag previews, send the final position on release. |
| [`(playback/selection)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/selection) | Collect the result of the file picker once it is ready. |
| [`(playback/speed! rate)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/speed!) | Set the playback multiplier from 0.5 to 2. Use 1 for normal speed. |
| [`(playback/status)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/status) | Check the current state of the media player. |
| [`(playback/video! box)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/video!) | Show the video centered in absolute viewport bounds, preserving its aspect ratio. |
| [`(playback/video-size)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/video-size) | Read the source dimensions before fitting the video into its display area. |
| [`(playback/volume! level)`](https://moi-meta.github.io/moi/v2.3.0/#moi-playback@0.7.0/volume!) | Set the player volume from 0 (silent) to 1 (full). |

## Audio focus and ordered playback

Call `(playback/audio-focus! :game)` or `(playback/audio-focus! :media)` before loading a track. The Android platform player will accept delayed focus, duck to 20 percent or pause temporarily, and restore the same player and position on gain. Explicit pause, zero volume, permanent loss, backgrounding and disposal cancel pending recovery. Start again explicitly when ready. `:manual` retains the previous pause-on-loss policy. Desktop and external decoders keep their own policies.

```scheme
(def step (playback/playlist-controller tracks #t))
(case (step (playback/status) playing? playback/load-asset!)
  [(play) (playback/play!)]
  [(pause) (playback/pause!)]
  [else (void)])
```

Call from an effect on status or intent changes. A controller consumes one ordered list. Recreate it for a new list or after failure. The boolean enables wrapping. Short effects stay in moi-sound. Shuffle and editable queue policy belong to the caller.

# Changelog

Versions are wire-protocol versions (`O3DS_VERSION_TAG` in `CMakeLists.txt`).

## Unreleased

- Documentation: refreshed the Sphinx pages (connector and model class lists,
  app usage, plugins, getting started) and removed references to missing pages.
- Repository tidy-up:
  - Removed the Repeater and XSensTest apps, the xsens parser and the unbuilt
    websocket connector.
  - Removed the CML and nlohmann_json submodules.
  - Removed the NSIS installer and `package.py`. Releases come from CI.
  - Added CMake build options.
  - FbxStream finds the FBX SDK through `FBX_SDK_ROOT` and is skipped if the
    SDK is missing.

## 1.0.7

- Named curves: `Curves {uuid, name, names}` and `CurvesUpdate {uuid, values}`,
  appended to `SubjectList` as `curves` and `curve_updates`. Curves under the
  uuid of a performer, rigidbody or camera belong to that subject; under any
  other uuid they are a subject of their own (`CurveSubject`). Every value is
  sent every packet, in the order of the names.
- `Subject::mCurveNames` / `mCurveValues` on every subject; a `CurveSubject`
  with no transforms passes `calcMatrices()`.
- Additive: a 1.0.6 receiver reads a 1.0.7 packet unchanged and never sees the
  curves. A packet with no curves is unchanged.

## 1.0.6

- `Subject::parse()` clears its own transform list. This is a receiver-side
  fix, not a wire change. `SubjectList::parse()` cleared performers and
  rigidbodies at the call site but never cleared cameras, so a camera's
  transform list grew by its own size on every full packet.

## 1.0.5

- Time envelope on `SubjectList`: clock domain and instance, exact ns, quality,
  device time, and the timecode's rate and drop-frame flag.
- Additive: a 1.0.4 receiver reads a 1.0.5 packet unchanged, and a 1.0.5
  receiver sees `time_version` 0 from a 1.0.4 sender.

## 1.0.4

- Removed unused subjects and added all matrices.

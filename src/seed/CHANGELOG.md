# Changelog

All notable changes to this project will be documented in this file.

---

## [8.0.0]

### Added
- `softSequence` behavior implementing SEED 7.2 soft sequence
- `hardSequence` behavior using forgetting/remembering mechanisms

### Changed
- Removed old `seq` behavior
- State variables type changed from `DOUBLE` to `BOOL`

### Notes
- Sequential mechanisms need testing

### Breaking Changes
- Double state variables are no longer supported

---

## [7.2.0]

### Added
- Soft sequence via `seq` schema
- Timer behavior for delayed variable setting
- Simplified `wm_*` functions in Behavior class

### Changed
- Contribution management functions redesigned:
  - `setContribution`
  - `getContribution`

### Notes
- Further testing required

---

## [7.1.0]

### Added
- `rate` variable for behavior frequency control

### Changed
- Deprecated `rtm` (still present but should be removed)

---

## [7.0.0]

### Added
- Docker support
- BehaviorBasedSystem (BBS)
- Self-registering behaviors
- Automatic CPP file detection

### Changed
- Renamed Behaviours → Behaviors
- General architecture redesign

### Notes
- CPP detector may require clean/build

---

## [6.0.0]

### Added
- ROS2 support
- One-shot competition mechanism:
  - `wmv_withdraw`
  - `wmv_solve_once`

### Changed
- Competition logic updated (no reset on select)

### Known Issues
- GUI crash when calling `forget(...)`

---

## [5.0.0]

### Added
- ROS interface `rosStream` services:
  - add_node, del_node, set_reg, set_wmv
- SEED_NAME support
- Multiple LTM support
- Regulations lists in LTM

### Changed
- WMV behaviors updated
- rtm/emph separation clarified
- LTM contribution starts from 0

### Fixed
- `ston` uses `std::locale::classic()`

### Known Issues
- "." operator in schema names does not work
- "Sneaking in" competition issue (not solved)

---

## [4.0.0]

### Added
- NeuralNetwork API (unstable)
- Random class
- Kinesthetic teaching behaviors

### Changed
- Competition for variables restructured
- Sequential behaviors improved

---

## [3.2.0]

### Added
- Stable `vocalStream` and `say` behaviors

---

## [3.1.0]

### Fixed
- Behavior deallocation

### Changed
- GUI updated (unstable)

---

## [3.0.0]

### Added
- SWI-Prolog LTM interface
- Unique ID for WM nodes
- Detached threads
- Sequential behaviors

### Notes
- Possible ID overflow in long runs

---

## [2.1.0]

### Added
- Qt5 GUI
- WMV history (unstable)

### Changed
- LTM reorganized as object
- `map` → `unordered_map`

### Fixed
- `seed_time` elapsed bug

---

## [2.0.0]

### Added
- Learning support
- seed_utils modules:
  - debug, geometry, time, cv
- Namespace `seed`
- First changelog

### Changed
- Core refactoring into cpp/h files
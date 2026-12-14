# Defender / المدافع (difficulty 8)
- Replaces Medium. Saves with Easy (1) or Medium (2) migrate to 8, without resetting the saved board; the other level IDs are unchanged.
- Captures are mandatory. Choose any complete route, even if another captures more. Once the route begins each continuation along it is compulsory. If different paths reach the same square, choose the path in the dialog.
- The C++20 Defender search explores forced captures and crowning beyond the normal horizon, compares against the opponent's best reply, and favors fewer replies and sound bait when evaluations tie. Mate scores favor shorter wins. It has no deliberate losses or proof of general invincibility.
- Automatic search cap: 10 seconds for Defender, 3 seconds or less for the other levels. Optional choices include 3/6/10/15/20 seconds; easy forced moves can return early.
- Native rules tests: `g++ -std=c++20 -O2 -pthread tests/engine_test.cpp -o build/engine_test && build/engine_test`.
- Reproduce budget comparison after building WASM: `node tests/defender-benchmark.cjs`. Search depth and results depend on the position and device; deeper iterations do not guarantee a stronger move.

One local WASM run on the 10×10 opening completed depths **10 / 10 / 11 / 11 / 11** at 3 / 6 / 10 / 15 / 20 seconds, respectively. It chose the same opening move at all five settings. Auto uses 10 seconds for Defender as a tradeoff; 15 and 20 seconds are optional for more difficult positions.

## Android 3.4: multicore and adaptive timing
In the Android APK, choose Defender (🛡️ المدافع), then choose **Auto** for both time and CPU. Auto CPU requests two workers, if the device has them. Turbo requests four. Android's current thermal status caps a hot device to two at moderate throttling and one at severe or higher, including manual choices. The display reports the effective workers and search milliseconds; one legal move does not start parallel search. Android parallel workers each keep their own session and ordering table. A completed iteration accounts for every legal reply under the revised capture rule.

Auto time has a 10-second ceiling, not a 10-second wait. It can return immediately for a forced move or a proven win, or early for a large and stable lead after at least six completed search depths, when every alternative has been checked at that depth. A manually selected time uses that ceiling without heuristic early exit. A 650-ms desktop test on the 10×10 starting position completed depth 9 at 1, 2 and 4 workers. Higher node counts did not change completed depth in that test; the OnePlus 15 itself has not been measured.

Run Android tests: `g++ -std=c++20 -O2 -pthread android-native/defender-tests.cpp -o build/defender-tests && build/defender-tests`. The app version code is 7. Existing user saves are compatible only when Android accepts the APK as an update with the existing signing certificate.

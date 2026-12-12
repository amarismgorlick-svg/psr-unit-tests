# PAC195x Unit Tests

- Google Test (gtest) unit tests for PAC195x functionality, and range and boundary checks.
- Contains only the standalone test framework. PAC195x code found in PSR's repo.

## Adding to PSR Component Repository

- Add `[pac195x_tests.cpp]` to test directory inside PSR repository.

## Note & Current Milestone

- Created initial testing suite (gtest)
- investigated pac195x software only functions and wrote tests against them, found testable functionality
- This is not compilable on it's own. Must be added to PSR code and install gtest framework.
- Tests are not fully functional yet, issues with internal methods that have to be connected to hardware. Some software tests were written against are private so still in progress.
- test suite is not yet integrated into the build.  Pico SDK and build-system configuration is required. Accidentally worked a little backwards originally.


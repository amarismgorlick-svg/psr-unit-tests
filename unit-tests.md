# Unit Tests

Intended author: Amaris Gorlick

1. Purpose   
Firstly, to implement unit test framework and then improve current software reliability with tests. To test functionality of software systems. This looks into the different micro controller and code systems to write unit tests to assess the outputs. Find failures in the functionality of the code and systems, and create tests to verify that future code changes will work.   
2. Requirements    
- gtest (Google Test)
- CMake
- VS Code, optional
- Git
- Pico SDK
- PAC195x code   
3. Architecture
  - Singular .cpp test file   
  - Currently testing for: boundaries, math logic, channel validation, conversions
4. Rationale
- Keeping all tests in one .cpp for simplicity
- using gtest for ease of integrating with c++ and general industry standard
- tests for software only due to limitation of access to hardware
5. Failure modes
- not integrated to build
- Pico SDK required
- Some tests may be written against internal methods
6. Testing procedures
- in progress
7. Lessons learned   
Worked backwards a little on this project and realized afterwards. Should have integrated into build environment before writing tests, I only set up testing framework. Although some methods that were tested against weren't hardware dependent, they were internal and couldn't be accessed the way the tests are currently written.

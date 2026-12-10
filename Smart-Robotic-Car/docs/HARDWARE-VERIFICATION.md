# Hardware verification

| Component | Status |
|---|---|
| OV3660 camera pin mapping | USER VERIFIED |
| Standalone camera initialization | USER VERIFIED |
| Standalone Wi-Fi camera streaming | USER VERIFIED |
| Camera GPIO allocation | PROVIDED AND VERIFIED BY USER |
| External peripheral GPIO allocation | PROVIDED BY USER |
| Duplicate GPIO check | PASSED FOR PROVIDED MAPPING |
| Camera SCCB and external I2C coexistence | INTEGRATION TEST REQUIRED |
| Camera and ultrasonic coexistence | INTEGRATION TEST REQUIRED |
| Camera and final website integration | TEST REQUIRED |
| Full system operation | HARDWARE TEST REQUIRED |

The original working camera project files were not present in the supplied repository. Only the verified settings in `PRD.md` could be inspected and integrated. The level converter must be verified as suitable for open-drain I2C, and actual pull-ups, cable length, power sequencing, servo pulse limits, and stopping distance must be checked on hardware.


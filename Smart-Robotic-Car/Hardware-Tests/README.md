# Hardware tests

Open each test from its same-named folder. Motor and servo tests require the exact word `ENABLE`. Integration tests keep actuator movement disabled. Follow `docs/TESTING-GUIDE.md` and record real results; do not skip the stated order.

For the driving Bluetooth pair, upload `Test-HC05-Nano` to the Nano transmitter and `Test-HC05-Uno` to the motor Uno receiver. Open both Serial Monitors at 9600 baud. The Nano sends production-format movement messages and the Uno returns an acknowledgement for every complete line.

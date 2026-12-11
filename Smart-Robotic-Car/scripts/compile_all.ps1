$ErrorActionPreference = 'Stop'
if (-not (Get-Command arduino-cli -ErrorAction SilentlyContinue)) {
  throw 'arduino-cli is not installed or not in PATH.'
}

$root = Split-Path -Parent $PSScriptRoot
$targets = @(
  @{ Path = 'Arduino-Nano-MPU-Driver'; Fqbn = 'arduino:avr:nano:cpu=atmega328old' },
  @{ Path = 'Arduino-Nano-MPU-Target'; Fqbn = 'arduino:avr:nano:cpu=atmega328old' },
  @{ Path = 'Arduino-Uno-4TTDC'; Fqbn = 'arduino:avr:uno' },
  @{ Path = 'Arduino-Uno-3Servo'; Fqbn = 'arduino:avr:uno' },
  @{ Path = 'ESP32-S3-CAM-MainController'; Fqbn = 'esp32:esp32:esp32s3:PSRAM=opi' }
)

foreach ($target in $targets) {
  arduino-cli compile --fqbn $target.Fqbn (Join-Path $root $target.Path)
}


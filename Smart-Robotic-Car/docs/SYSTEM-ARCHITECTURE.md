# System architecture

The ESP32 is the coordinator. It owns mode, arming, Emergency Stop, web control, automatic driving, sensors, and camera features. Uno 1 owns motors and Uno 2 owns servos. Each Uno also stops locally when communication is lost. The Nano controllers communicate only with their paired Uno in Manual mode.

```mermaid
sequenceDiagram
  Browser->>ESP32: Select mode
  ESP32->>Uno 1: Stop, disarm, new mode
  ESP32->>Uno 2: Stop, disarm, new mode
  Browser->>ESP32: Explicit arm
  loop every 200 ms
    ESP32->>Uno 1: command/heartbeat
    ESP32->>Uno 2: command/heartbeat
    Uno 1-->>ESP32: status
    Uno 2-->>ESP32: status
  end
```

Priority is Emergency Stop, critical fault, obstacle safety, communication timeout, then active mode. A failed transition leaves the system stopped and disarmed.


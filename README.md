# Curling Timer - ESP32 Project

![Project Logo](screenshots/logo.png)

A modern, open-source ESP32-based curling timer application with a sleek web interface. Built for competitive curling events with precise timing, countdown features, and configurable game modes.

## ✨ Key Features

- **Global Countdown Mode** - Configurable countdown modes with clear descriptions
- **Auto-Cap Expiration** - Expiration automatically clamped to game duration
- **Enhanced UI** - Improved layout with better progress indicators and spacing
- **Multi-Form Support** - Consistent interface across Quick Game, Schedule, and League modes
- **Global Configuration** - Countdown settings applied globally across all game modes
- **Improved Error Handling** - Clear error messages and validation

## 🖼️ Feature Screenshots

![Main Interface](screenshots/main.png)
*Main interface showing countdown timer with progress bar and game settings*

![Config Page](screenshots/config.png)
*Settings page with countdown mode explanations and global configuration*

![Schedule Game](screenshots/schedule.png)
*Schedule game setup with league integration and time configuration*

![League Edit](screenshots/league.png)
*League editing interface with global countdown defaults*

## 🚀 Getting Started

### Prerequisites
- ESP32 development environment (ESP-IDF 5.5.5+)
- Esphome 2026.9.1+
- Python 3.10+
- Git

### Installation
1. Clone the repository:
```bash
git clone https://github.com/jaydenrussell/esp32-curling-timer.git
cd esp32-curling-timer
```

2. Install [ESPHome](https://esphome.io):
```bash
pip install esphome
```

3. Configure your ESP32 device:
```bash
cp esphome/secrets.yaml.example esphome/secrets.yaml
# Edit secrets.yaml with your WiFi credentials and other settings
```

4. Compile and flash:
```bash
esphome compile esphome/curling-timer.yaml
esphome upload esphome/curling-timer.yaml
```

## 🛠️ Usage

### Web Interface
Access the web interface at `http://<your-esp32-ip>:8080` after flashing the device.

Key features in the web UI:
- Global countdown mode configuration
- Game duration settings (up to 179 minutes)
- Pre-game countdown settings
- End configuration options
- Quick game presets
- Output relay configuration

### API Endpoints
The device exposes several API endpoints for integration:
- `/status` - Current status and timer information
- `/config` - Configuration endpoints
- `/api/*` - Additional API endpoints for integration

## 📂 Project Structure

```
esp32-curling-timer/
├── external_components/          # Web UI and external components
├── esphome/                    # ESPHome configuration files
├── tests/                      # Test suite
├── release-assets/             # Pre-built binaries and assets
├── docs/                       # Documentation
└── README.md                   # This file
```

## 🧪 Testing

Run the host test suite:
```bash
cd tests/host
./run.ps1
```

All 164 tests pass with 1531 assertions.

## 🤝 Contributing

We welcome contributions! Please:
1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Ensure all tests pass
5. Submit a pull request

Please follow our [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) and [CONTRIBUTING.md](CONTRIBUTING.md) guidelines.

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

Special thanks to the ESP32 community and all contributors who have helped make this project possible.
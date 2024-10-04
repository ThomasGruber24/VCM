Here's a README for the entire repository, taking into account all the different sections and the context of the team:

---

# BYU-I Racing: Formula Hybrid and Electric Repository

Welcome to the **BYU-I Racing** team's repository! 🏎️ This repository serves as a comprehensive hub for all our code and documentation related to our participation in the **Formula Hybrid and Electric** racing league. It includes everything from dashboard code and vehicle control modules to tutorials for new team members.

## Repository Structure
This repository is organized into the following folders:

### 1. `dashboardDisplay`
This folder contains the code for our vehicle’s dashboard display. It manages real-time data visualization, including speed, RPM, temperature, and other critical metrics for driver awareness during a race.

### 2. `ESP32-PIO-VCM`
The `ESP32-PIO-VCM` folder contains legacy code for our Vehicle Control Module (VCM) developed using PlatformIO. While this code is functional, we have temporarily shifted away from PlatformIO for simplicity. We plan to migrate back to this setup as the project evolves and requires more advanced features.

### 3. `ESP32-VCM`
This folder contains the current code for the ESP32-based Vehicle Control Module developed in the Arduino IDE. It is actively maintained and used because of the Arduino IDE's user-friendly interface. This module handles key functions such as CAN communication, sensor integration, and control signals.

### 4. `Tutorials`
The `Tutorials` folder is aimed at onboarding new members of the Electrical Team. It includes step-by-step guides on Arduino programming, FreeRTOS, and various embedded system topics. Check out our tutorial series [here](Tutorials) to get started!

## Getting Started
If you're new to the project, start by exploring the `Tutorials` folder to familiarize yourself with the basics of Arduino and ESP32 development. Once comfortable, you can dive into the different sections of our code to understand the specifics of the dashboard and VCM functionalities.

## Future Plans
- **PlatformIO Migration:** As our VCM codebase grows, we plan to migrate back to PlatformIO to take advantage of its advanced project management features.
- **Enhanced Dashboard:** We aim to add more features to the dashboard, including customizable layouts and additional telemetry data.
- **New Tutorials:** We’re expanding our tutorial series to cover more advanced topics like CAN bus communication, sensor fusion, and telemetry systems.

## How to Contribute
We welcome contributions from all team members! If you have an idea or spot an issue:
1. Fork the repository.
2. Create a new branch.
3. Make your changes and submit a pull request.

If you’re unsure where to start, check out the [Issues](../../issues) tab for a list of ongoing tasks.

## Contact
For any questions or support, feel free to reach out to the Electrical Team leads on Discord or send an email to [team@byuiracing.org](mailto:team@byuiracing.org).

## License
This project is licensed under the MIT License—see the [LICENSE](LICENSE) file for details.

---

Let me know if you'd like any adjustments or if there are specific details you want to emphasize!
# Device Testing Framework (DTF)

The **Device Testing Framework (DTF)** is a versatile environment designed for centralized device management and automated testing. It leverages a robust C++/Qt backend and a flexible scripting engine to control devices across various protocols, providing a comprehensive solution for hardware validation and monitoring.

## Key Features

- **Centralized Device Management:** Manage multiple devices concurrently using drivers like SSH and Modbus TCP.
- **Scriptable Automation:** Utilize **QtScript** (JavaScript) to automate test sequences and complex device interactions.
- **Modular Driver Architecture:** Easily extendable to support new device protocols through its driver interface.
- **Multi-Interface Support:** Provides both a native Qt-based frontend and a web-based interface for remote management.
- **Reporting System:** Integrated reporting tools to track and document test results.
- **User and Session Management:** Built-in account and session handling for secure access and collaboration.

## Project Structure

- **/Backend:** Core C++ engine responsible for device communication, script execution, and system logic.
- **/Frontend:** Qt-based user interface for local monitoring and control.
- **/Model:** Shared data models for accounts, devices, tests, and reports.
- **/Request:** Communication layer handling internal requests and external API calls.
- **/Webserver:** PHP-based web interface (powered by Doctrine ORM) for remote access and management.

## Prerequisites

- **Qt 5.x** (with QtScript and network modules)
- **libmodbus** (v3.1.x or higher recommended)
- **PHP 7.x/8.x** (for the web interface)
- **MySQL/MariaDB** (for data persistence)
- **Composer** (for PHP dependencies)

## Setup and Installation

1. **Build Backend/Frontend:** Use `qmake` and `make` (or Qt Creator) to compile the C++ components.
   ```bash
   qmake DeviceTestingFramework.pro
   make
   ```
2. **Setup Webserver:** Navigate to the `/Webserver` directory and install dependencies.
   ```bash
   composer install
   ```
3. **Configure Database:** Import the initial schema from `/Backend/doc/data.sql` and update the database configuration in the webserver and backend.

## Usage

1. Start the **Backend** application to begin device polling and script execution.
2. Use the **Frontend** UI to monitor real-time data and trigger test programs.
3. Access the **Web Interface** for remote reporting and management.

## License

This project is licensed under the **PolyForm Noncommercial License 1.0.0**. 

**Non-Commercial Use Only.** You may use this software for non-commercial purposes only. Commercial use is strictly prohibited without a separate license. 

**NO WARRANTY.** THIS SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED. THE AUTHORS OR COPYRIGHT HOLDERS SHALL NOT BE LIABLE FOR ANY CLAIM, DAMAGES, OR OTHER LIABILITY.

See the `LICENSE` file for the full terms.

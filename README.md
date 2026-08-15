# AI-Based Transformer Health Monitoring System with IoT

An AI- and IoT-enabled transformer health monitoring prototype developed by students of the Department of Electrical and Electronics Engineering, Basaveshwar Engineering College, Bagalkote.

## Project Overview

The system is designed for real-time monitoring of transformer operating conditions using an ESP32. It monitors voltage, current, and temperature, processes the measurements using an on-device TinyML/AI approach, classifies transformer health as **Normal, Warning, or Critical**, and provides local and remote monitoring through an LCD and web/cloud dashboard.

## Key Features

- Real-time voltage, current, and temperature monitoring
- ESP32-based sensing and processing
- TinyML / on-device AI health prediction
- Normal / Warning / Critical health classification
- LCD-based local monitoring
- Web/cloud dashboard for remote monitoring
- AI health/confidence score
- Relay-based protective action for critical conditions
- Historical readings and graphical monitoring

## Hardware

- ESP32 microcontroller
- Voltage sensor
- ACS712 current sensor
- DHT11/temperature sensor
- 16x2 LCD display
- Relay module
- Transformer and rectifier/power-supply circuit
- Connecting components

## Methodology

1. Acquire voltage, current, and temperature data.
2. Process and calibrate the sensor readings on the ESP32.
3. Run the lightweight AI/TinyML prediction process.
4. Classify transformer condition as Normal, Warning, or Critical.
5. Display readings and status locally on the LCD.
6. Send readings and AI status to the dashboard.
7. Trigger protective relay actions when critical conditions are detected.

## Reported Results

The project documentation reports a 94.2% AI prediction confidence/accuracy figure and demonstrates real-time monitoring, dashboard visualization, and relay-based protection.

## Repository Contents

```text
AI-Based-Transformer-Health-Monitoring-IoT/
├── README.md
└── docs/
    ├── AI-Based-Transformer-Health-Monitoring-Research-Paper.pdf
    ├── AI-Based-Transformer-Health-Monitoring-Project-Report.pdf
    └── AI-Based-Transformer-Health-Monitoring-Project-Poster.pdf
```

## Important Note

This repository currently contains the project documentation that was available for upload. The ESP32 source code, AI model files, dataset, dashboard source code, and circuit/source files were **not included** because they were not provided with the uploaded materials.

If those files become available, they can be added under folders such as `firmware/`, `ai-model/`, `dashboard/`, and `dataset/`.

## Authors

Madhu Hombalmath  
Vidyavati Shiragumpi  
Kirangouda Hiregoudra  
Prajval Shiggavi

Department of Electrical and Electronics Engineering  
Basaveshwar Engineering College, Bagalkote, Karnataka, India


## Firmware Note

The ESP32 firmware implements sensor acquisition, filtering, LCD output, web dashboard controls, Wi-Fi connectivity, and temperature-based relay protection. The methodology document describes the lightweight AI/anomaly-scoring approach, while the supplied firmware contains the monitoring and protection implementation.

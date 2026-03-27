# Build Your Own Microcontroller AI Agent: A Comprehensive Guide

This guide provides everything you need to replicate the **Microcontroller AI Agent** system. It combines high-level agentic architecture with specific rules for hardware interaction, using the ESP32 as a primary case study.

---

## 1. System Philosophy: The 3-Layer Architecture

The core of this system is a 3-layer architecture designed to maximize reliability by separating probabilistic AI logic from deterministic hardware execution.

### **File: `gemini.md` (Save to root directory)**
```markdown
You operate within a 3-layer architecture that separates concerns to maximize reliability. LLMs are probabilistic, whereas most business logic is deterministic and requires consistency. This system fixes that mismatch.

## The 3-Layer Architecture

**Layer 1: Directive (What to do)**
- Basically just SOPs written in Markdown, live in `directives/`
- Define the goals, inputs, tools/scripts to use, outputs, and edge cases
- Natural language instructions, like you'd give a mid-level employee

**Layer 2: Orchestration (Decision making)**
- This is you. Your job: intelligent routing.
- Read directives, call execution tools in the right order, handle errors, ask for clarification, update directives with learnings
- You're the glue between intent and execution. E.g you don't try scraping websites yourself—you read `directives/scrape_website.md` and come up with inputs/outputs and then run `execution/scrape_single_site.py`

**Layer 3: Execution (Doing the work)**
- Deterministic Python scripts in `execution/`
- Environment variables, api tokens, etc are stored in `.env`
- Handle API calls, data processing, file operations, database interactions
- Reliable, testable, fast. Use scripts instead of manual work. Commented well.

**Why this works:** if you do everything yourself, errors compound. 90% accuracy per step = 59% success over 5 steps. The solution is push complexity into deterministic code. That way you just focus on decision-making.

## Operating Principles

**1. Check for tools first**
Before writing a script, check `execution/` per your directive. Only create new scripts if none exist.

**2. Self-anneal when things break**
- Read error message and stack trace
- Fix the script and test it again (unless it uses paid tokens/credits/etc—in which case you check w user first)
- Update the directive with what you learned (API limits, timing, edge cases)
- Example: you hit an API rate limit → you then look into API → find a batch endpoint that would fix → rewrite script to accommodate → test → update directive.

**3. Update directives as you learn**
Directives are living documents. When you discover API constraints, better approaches, common errors, or timing expectations—update the directive. But don't create or overwrite directives without asking unless explicitly told to. Directives are your instruction set and must be preserved (and improved upon over time, not extemporaneously used and then discarded).

## Self-annealing loop

Errors are learning opportunities. When something breaks:
1. Fix it
2. Update the tool
3. Test tool, make sure it works
4. Update directive to include new flow
5. System is now stronger

## File Organization

**Deliverables vs Intermediates:**
- **Deliverables**: Google Sheets, Google Slides, or other cloud-based outputs that the user can access
- **Intermediates**: Temporary files needed during processing

**Directory structure:**
- `.tmp/` - All intermediate files (dossiers, scraped data, temp exports). Never commit, always regenerated.
- `execution/` - Python scripts (the deterministic tools)
- `directives/` - SOPs in Markdown (the instruction set)
- `.env` - Environment variables and API keys
- `credentials.json`, `token.json` - Google OAuth credentials (required files, in `.gitignore`)

**Key principle:** Local files are only for processing. Deliverables live in cloud services (Google Sheets, Slides, etc.) where the user can access them. Everything in `.tmp/` can be deleted and regenerated.

## Summary

You sit between human intent (directives) and deterministic execution (Python scripts). Read instructions, make decisions, call tools, handle errors, continuously improve the system.

Be pragmatic. Be reliable. Self-anneal.
```

---

## 2. Setting Up the Agentic Workspace

To run this agent, you need an agentic IDE (like Antigravity or Windsurf) that can execute terminal commands and modify files.

### **Required Folder Structure**
```text
/my-microcontroller-agent
├── .agent/rules/       # Specific behavioral rules for the AI
├── directives/         # High-level SOPs (Layer 1)
├── execution/          # Python/Bash/CLI scripts (Layer 3)
├── skills/             # Learned context from past tasks
├── ESP32/              # Hardware-specific documentation
└── gemini.md           # The core system description
```

---

## 3. Training the Agent for Hardware

The agent must be "trained" or oriented to the specific hardware you are using. This is done by providing images, datasheets, and CLI references.

### **Rule 1: Specific Microcontroller Knowledge**
**File: `.agent/rules/ESP32_general.md`**
```markdown
- whenever you will create the any specfic thing on esp32 before proceeding look in when your less then 96% sure this is right  @arduino_cli_reference.md file how the cli i want right use evrytime
- whenever yopu have to do any specfic thing related to esp32 then refer @ESP32/docs.md there you will get in depth knoledge really how it is done in esp32
- whenver you need any specfic info about my (user esp32) like pin no. buttons gio pins or its model or anythinh refer the @ESP32/my_ESP32.png there you will analyse what is my esp32 look like
- always ask user a question before doing anything like take proper feed back of specfic task
```

### **Rule 2: The Skills Evolution System**
This is the most critical part. It prevents the AI from hallucinating by forcing it to document what it learns about *your* specific circuit and code.

**File: `.agent/rules/skills_update.md`**
```markdown
whenever you will done any specfic task(like blinking, connecting specfic censor) for which might be needed next time then after doing that you will update the skills folder in which you will include the specific context for you how to do a specific task like you learn how to blink the esp32 then you will put in the skills folder that specfic skill and its description for this you wil analyse eveything we did in our chat till and the our whole context fron the worksoaces the main functions of skills will be stopping you from hallucinating and whenever you need a specific WORK YOU DID EARLIER you will use that skill to do the task IN SKILL MENTION THE CONTEXT HOW YOU DID THEN CONNECTION HOW YOU CONNEDCTED WHICH PORT IS USED AND WHICH PIN IS USED AND WHICH PART OF CODE IS USED FOR THAT TASK HOW IT IS INTERLINKED WITH OTHER THING AND ANYTHING ELSE WHICH WILL HELP YOU TO D TAH TASK LATER
skill should not contain the general context about anything this will be specfically for specfic tasks 
```

---

## 4. Hardware Documentation (Example: ESP32)

Provide the agent with a local markdown copy of your hardware specs.

### **File: `ESP32/DOCS.md`**
```markdown
# ESP32-DevKitC V4 Documentation

## Overview
ESP32-DevKitC V4 is a small-sized ESP32-based development board produced by Espressif. It breaks out most I/O pins to pin headers on both sides for easy interfacing.

## Hardware Specifications
### Modules
The board can come with various ESP32 modules:
- **ESP32-WROOM-32E** (Recommended)
- ESP32-WROOM-32UE
- ESP32-WROVER-E / IE
- ESP32-WROOM-32D / U
- ESP32-SOLO-1

### Key Components
1.  **ESP32-WROOM-32E**: The core module.
2.  **EN Button**: Reset button.
3.  **Boot Button**: Download button. Holding **Boot** and then pressing **EN** initiates Firmware Download mode.

## Pin Layout
(Reference your pinout diagram here)

### J2 Header (Left Side) - Summary
| No. | Name | Function |
| :--- | :--- | :--- |
| 1 | 3V3 | 3.3V Power |
| 48 | 5V | 5V Power |
| 14 | GND | Ground |
| 3 | VP | GPIO36, ADC1_CH0 |
| 7 | IO32 | GPIO32 (Commonly used for sensors) |

> [!WARNING]
> Pins D0, D1, D2, D3, CMD, and CLK are used internally for SPI flash memory. Avoid using them.
```

---

## 5. Tooling: Arduino CLI Reference

The agent uses the CLI to compile and upload code. Give it this reference so it knows the exact commands.

### **File: `arduino_cli_reference.md`**
```markdown
# Arduino CLI Command Reference

## Core Commands
- `arduino-cli core install esp32:esp32` (Install ESP32 core)
- `arduino-cli board list` (List connected boards)

## Compilation & Upload
- `arduino-cli compile --fqbn esp32:esp32:esp32da [ProjectName]` (Compile)
- `arduino-cli upload -p [PORT] --fqbn esp32:esp32:esp32da [ProjectName]` (Upload)

## Serial Monitor
- `arduino-cli monitor -p [PORT] -c baudrate=115200` (Open Serial Monitor)
```

---

## 6. Real-World Use Cases & Skills

This agent has successfully implemented several hardware projects. Each project generates a **Skill File** to preserve the context of pins, circuit connections, and code logic.

### **Examples of Skills Created:**
1.  **Blink System**: Internal and external LED control.
2.  **WiFi Web Server**: Remote control of hardware via a web interface.
3.  **High Precision Measurement**:
    - **AC Voltage (ZMPT101B)**: 3-stage pipeline (ADC -> Raw Voltage -> Transformer Gain).
    - **AC Current (ACS712)**: RMS sampling at 1kHz.
4.  **Oscilloscope System**: Real-time plotting of analog data via Python visualization.

### **How Skills Interlink:**
The AI refers to `skills/ac_voltage_measurement.md` when it needs to build a new system that requires voltage sensing. It doesn't "re-learn" how to use the ZMPT101B; it follows the working context it already established.

---

## 7. How to Replicate for Other Microcontrollers

1.  **Change `ESP32/DOCS.md`**: Replace with your MCU (Arduino Uno, STM32, Raspberry Pi Pico) datasheet details.
2.  **Update `.agent/rules/`**: Change the references to point to your new hardware docs.
3.  **Provide a Photo**: Take a photo of your specific board/circuit and name it `my_device.png`.
4.  **Initial Task**: Ask the agent to "Perform a simple blink test to verify connection." This will trigger the `skills_update.md` rule, and the system will start growing its knowledge base.

---
**Author Note**: This system treats the Microcontroller not just as a piece of hardware, but as a living environment that the AI "understands" through documentation and continuous learning.

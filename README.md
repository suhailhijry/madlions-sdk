# MadLions Open SDK (unofficial)

A very simple SDK for MadLions keyboards (two headers), that can be used to read raw travel values of analog keyboards. (Can be extended for other types of hall effect keyboards).

Inspired by [AnalogSense's JavaScript SDK](https://github.com/AnalogSense/JavaScript-SDK).

## Usage

Just include copy and include the two headers ( ```HidApiMadLionsBackend.hpp``` & ```MadlionsHE.hpp```) to your program.

## Example

```main.cpp``` includes a simple program that uses rtmidi and loopMIDI to be used as an ad-hoc MIDI controller on windows.


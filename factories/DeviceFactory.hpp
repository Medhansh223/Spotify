#pragma once
#include "../device/IAudioOutputDevice.hpp"
#include "../device/BluetoothSpeakerAdapter.hpp"
#include "../device/WiredSpeakerAdapter.hpp"
#include "../device/HeadphonesAdapter.hpp"
#include "../enums/DeviceType.hpp"

using namespace std;

class DeviceFactory {
public:
    static IAudioOutputDevice* createDevice(DeviceType deviceType) {
        switch (deviceType) {
            case DeviceType::BLUETOOTH:
                return new BluetoothSpeakerAdapter(new BluetoothSpeakerAPI());
            case DeviceType::WIRED:
                return new WiredSpeakerAdapter(new WiredSpeakerAPI());
            case DeviceType::HEADPHONES:
                return new HeadphonesAdapter(new HeadphonesAPI());
        }
    }
};
ngokhoi@pop-os:~$ adb shell getevent -il
add device 1: /dev/input/event9
  bus:      0019
  vendor    0001
  product   0001
  version   0100
  name:     "gpio_keys"
  location: "gpio-keys/input0"
  id:       ""
  version:  1.0.1
  events:
    KEY (0001): KEY_VOLUMEDOWN        KEY_VOLUMEUP          KEY_POWER
  input props:
    <none>
add device 2: /dev/input/event10
  bus:      0018
  vendor    0000
  product   0000
  version   0000
  name:     "sec_touchscreen"
  location: "sec_touchscreen/input1"
  id:       ""
  version:  1.0.1
  events:
    KEY (0001): KEY_HOMEPAGE          BTN_TOOL_FINGER       BTN_TOUCH             01c7
    ABS (0003): ABS_X                 : value 0, min 0, max 719, fuzz 0, flat 0, resolution 0
                ABS_Y                 : value 0, min 0, max 1519, fuzz 0, flat 0, resolution 0
                ABS_MT_SLOT           : value 0, min 0, max 4, fuzz 0, flat 0, resolution 0
                ABS_MT_TOUCH_MAJOR    : value 0, min 0, max 255, fuzz 0, flat 0, resolution 0
                ABS_MT_TOUCH_MINOR    : value 0, min 0, max 255, fuzz 0, flat 0, resolution 0
                ABS_MT_POSITION_X     : value 0, min 0, max 719, fuzz 0, flat 0, resolution 0
                ABS_MT_POSITION_Y     : value 0, min 0, max 1519, fuzz 0, flat 0, resolution 0
                ABS_MT_TRACKING_ID    : value 0, min 0, max 65535, fuzz 0, flat 0, resolution 0
                003e                  : value 0, min 0, max 65535, fuzz 0, flat 0, resolution 0
    SW  (0005): SW_PEN_INSERTED
  input props:
    INPUT_PROP_DIRECT
add device 3: /dev/input/event8
  bus:      0018
  vendor    0000
  product   0000
  version   0000
  name:     "Codec3035 Headset Events"
  location: "5-0003"
  id:       ""
  version:  1.0.1
  events:
    KEY (0001): KEY_VOLUMEDOWN        KEY_VOLUMEUP          KEY_MEDIA             KEY_VOICECOMMAND
    SW  (0005): SW_HEADPHONE_INSERT   SW_MICROPHONE_INSERT
  input props:
could not get driver version for /dev/input/mouse0, Inappropriate ioctl for device
    <none>
add device 4: /dev/input/event4
  bus:      0018
  vendor    0000
  product   0000
  version   0000
  name:     "step_cnt_sensor"
  location: ""
  id:       ""
  version:  1.0.1
  events:
    REL (0002): REL_X                 REL_Y                 REL_MISC
  input props:
    <none>
add device 5: /dev/input/event0
  bus:      0000
  vendor    0000
  product   0000
  version   0000
  name:     "meta_event"
  location: ""
  id:       ""
  version:  1.0.1
  events:
    REL (0002): REL_HWHEEL            REL_DIAL
  input props:
    <none>
add device 6: /dev/input/event5
  bus:      0018
  vendor    0000
  product   0000
  version   0000
  name:     "step_det_sensor"
  location: ""
  id:       ""
  version:  1.0.1
  events:
    REL (0002): REL_X                 REL_Y                 REL_MISC
  input props:
    <none>
add device 7: /dev/input/event6
  bus:      0018
  vendor    0000
  product   0000
  version   0000
  name:     "proximity_sensor"
  location: ""
  id:       ""
  version:  1.0.1
  events:
    ABS (0003): ABS_DISTANCE          : value 0, min 0, max 1, fuzz 0, flat 0, resolution 0
  input props:
    <none>
add device 8: /dev/input/event1
  bus:      0018
  vendor    0000
  product   0000
  version   0000
  name:     "accelerometer_sensor"
  location: ""
  id:       ""
  version:  1.0.1
  events:
    REL (0002): REL_X                 REL_Y                 REL_Z                 REL_DIAL
                REL_MISC
  input props:
    <none>
add device 9: /dev/input/event2
  bus:      0018
  vendor    0000
  product   0000
  version   0000
  name:     "SignificantMotionDetector"
  location: ""
  id:       ""
  version:  1.0.1
  events:
    REL (0002): REL_MISC
  input props:
    <none>
add device 10: /dev/input/event7
  bus:      0018
  vendor    0000
  product   0000
  version   0000
  name:     "grip_sensor"
  location: ""
  id:       ""
  version:  1.0.1
  events:
    REL (0002): REL_MISC
  input props:
    <none>
add device 11: /dev/input/event3
  bus:      0018
  vendor    0000
  product   0000
  version   0000
  name:     "tilt_sensor"
  location: ""
  id:       ""
  version:  1.0.1
  events:
    REL (0002): REL_MISC
  input props:
    <none>
could not get driver version for /dev/input/mice, Inappropriate ioctl for device
ngokhoi@pop-os:~$
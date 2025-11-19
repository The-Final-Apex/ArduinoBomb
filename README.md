# ArduinoBomb
 Found this lurking in my Documents(Its just an airsoft bomb code)
 
 
     Microcontroller: Arduino board (Uno, Nano, etc.)

    IR Receiver: Connected to pin 11

    Buttons: 4 tactile buttons on pins 2-5

    Buzzer: Connected to pin 6
    
    
    Main States

    Disarmed: The system is ready to be armed.

    Armed: The bomb is working and it is counting down.

    Disarming Mode: Type in the disarm codes.

    Explained: The system is in a failed state.

How it works
Armed Sequence

    Enter Arm Code: Press Button 1 to start. This will make the camera capture three IR codes.

    Confirm Arm: Press Button 2 to set the system to use the codes that have been captured.

    Armed State: The system starts beeping randomly.

This is the order in which the weapons are to be made safe.

    Start Disarm: Press button 3 to put the gun into disarming mode.

    Enter Codes: Use the remote to capture three IR codes.

    Press 'Confirm Disarm'. Press Button 4 to confirm the codes.

        Success: The bomb was successfully disarmed using special tones.

        Failure: You can try three times before it explodes.

Features designed to keep you safe

    Debounce protection: There is a delay of 1000 milliseconds between taking photos of the IR code.

    Attempt Limiting: You can only try up to three times to disarm them.

    State Validation: It stops transitions from going wrong.

This is audio feedback.
Ticking Mode

    The device will make a random noise between 1000 and 2000 Hz every second when it is switched on.

    The beeps last for 100 milliseconds.

Explosion Sequence

    Tones that go up and down very quickly (10 times, 100 milliseconds on and off).

    The system is locked in an exploded state.

Success Tones

    There are three 800-Hz tones, each 150 milliseconds long, with 200 milliseconds between each one.

This is about setting up the IR remote.
Handling codes

    It uses the IRremote library to decode IR signals.

    Stores raw IR codes for arming and disarming.

    It uses something called 'debouncing' to stop codes from being used more than once.

    It works with different types of IR remote controls.

// command interface
interface Command {
    void execute();
    void undo();
}

// Receivers
class Light {
    public void on() {
        System.out.println("Light is ON");
    }

    public void off() {
        System.out.println("Light is OFF");
    }
}

class Fan {
    public void on() {
        System.out.println("Fan is ON");
    }

    public void off() {
        System.out.println("Fan is OFF");
    }
}

// Concrete Command for Fan
class FanOnCommand implements Command {
    private Fan fan;

    public FanOnCommand(Fan fan) {
        this.fan = fan;
    }

    @Override
    public void execute() {
        fan.on();
    }

    @Override
    public void undo() {
        fan.off();
    }
}

// Concrete Command for Light
class LightOnCommand implements Command {
    private Light light;

    public LightOnCommand(Light light) {
        this.light = light;
    }

    @Override
    public void execute() {
        light.on();
    }

    @Override
    public void undo() {
        light.off();
    }
}

// Invoker: Remote Controller with static array of 4 buttons
class RemoteController {
    private static final int numButtons = 4;
    private Command[] buttons;
    private boolean[] buttonPressed;

    public RemoteController() {
        buttons = new Command[numButtons];
        buttonPressed = new boolean[numButtons];
        for(int i=0; i< numButtons; i++) {
            buttons[i] = null;
            buttonPressed[i] = false;
        }
    }

    public void setCommand(int idx, Command cmd) {
        if(idx >= 0 && idx < numButtons) {
            buttons[idx] = cmd;
            buttonPressed[idx] = false;
        }
    }

    public void pressButton(int idx) {
        if (idx >= 0 && idx < numButtons && buttons[idx] != null) {
            if (!buttonPressed[idx]) {
                buttons[idx].execute();
            } else {
                buttons[idx].undo();
            }
            buttonPressed[idx] = !buttonPressed[idx];
        } else {
            System.out.println("No command assigned at button " + idx);
        }
    }
}

// main application
public class CommandPatternDemo {
    public static void main(String[] args) {
        // Create receivers
        Light light = new Light();
        Fan fan = new Fan();

        // Create commands
        Command lightOn = new LightOnCommand(light);
        Command fanOn = new FanOnCommand(fan);

        // Create invoker
        RemoteController remote = new RemoteController();

        // Assign commands to buttons
        remote.setCommand(0, lightOn);
        remote.setCommand(1, fanOn);

        // Simulate button presses
        System.out.println("Pressing button 0 (Light On):");
        remote.pressButton(0); // Light is ON

        System.out.println("Pressing button 1 (Fan On):");
        remote.pressButton(1); // Fan is ON

        System.out.println("Pressing button 0 again (Light Off):");
        remote.pressButton(0); // Light is OFF

        System.out.println("Pressing button 1 again (Fan Off):");
        remote.pressButton(1); // Fan is OFF
    }
} 
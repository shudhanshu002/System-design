interface Notification {
    void send();
}

class EmailNotification implements Notification {
    public void send() {
        System.out.println("Sending email");
    }
}

class SMSNotification implements Notification {
    public void send() {
        System.out.println("sending sms");
    }
}

class NotificationFactory {
    public static Notification create(String type) {
        if(type.equals("email")) {
            return new EmailNotification();
        }

        if(type.equals("sms")) {
            return new  SMSNotification();
        }

        throw new IllegalArgumentException("Invalid type");
    }
}

public class simple_fac {
    public static void main(String[] args) {
        Notification notification = NotificationFactory.create("email");

        notification.send();
    }
}

// 
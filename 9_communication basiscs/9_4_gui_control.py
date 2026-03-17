import tkinter as tk
import paho.mqtt.client as mqtt
import threading
import time

MQTT_BROKER = "test.mosquitto.org"
MQTT_PORT = 1883
SEND_TOPIC = "esp32/gui/command"
RECEIVE_TOPIC = "esp32/gui/sensor"

class MQTTGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("Arduino MQTT Control")
        self.root.geometry("500x400")
        
        self.client = mqtt.Client()
        self.client.on_connect = self.on_connect
        self.client.on_message = self.on_message
        self.connected = False
        
        self.create_widgets()
        self.connect_mqtt()
    
    def create_widgets(self):
        self.status_label = tk.Label(self.root, text="Disconnected", fg="red")
        self.status_label.pack(pady=10)
        
        send_frame = tk.LabelFrame(self.root, text="Send Command", padx=10, pady=10)
        send_frame.pack(pady=10, padx=20, fill="x")
        
        tk.Label(send_frame, text="Command:").grid(row=0, column=0, sticky="w")
        self.command_entry = tk.Entry(send_frame, width=30)
        self.command_entry.grid(row=0, column=1, padx=5)
        self.command_entry.insert(0, "LED_ON")
        
        tk.Button(send_frame, text="Send", command=self.send_command).grid(row=1, column=0, columnspan=2, pady=10)
        
        quick_frame = tk.Frame(send_frame)
        quick_frame.grid(row=2, column=0, columnspan=2, pady=5)
        
        tk.Button(quick_frame, text="LED ON", command=lambda: self.send_quick("LED_ON")).pack(side="left", padx=2)
        tk.Button(quick_frame, text="LED OFF", command=lambda: self.send_quick("LED_OFF")).pack(side="left", padx=2)
        tk.Button(quick_frame, text="READ", command=lambda: self.send_quick("READ_SENSOR")).pack(side="left", padx=2)
        
        receive_frame = tk.LabelFrame(self.root, text="Received Messages", padx=10, pady=10)
        receive_frame.pack(pady=10, padx=20, fill="both", expand=True)
        
        self.messages_text = tk.Text(receive_frame, height=10, width=50)
        self.messages_text.pack(fill="both", expand=True)
        
        self.sensor_label = tk.Label(self.root, text="Sensor Value: --", font=("Arial", 14), fg="blue")
        self.sensor_label.pack(pady=10)
    
    def connect_mqtt(self):
        try:
            self.client.connect(MQTT_BROKER, MQTT_PORT, 60)
            self.client.loop_start()
            self.status_label.config(text="Connecting...", fg="orange")
        except Exception as e:
            self.status_label.config(text=f"Failed: {e}", fg="red")
    
    def on_connect(self, client, userdata, flags, rc):
        if rc == 0:
            self.connected = True
            self.status_label.config(text="Connected", fg="green")
            self.client.subscribe(RECEIVE_TOPIC)
            self.add_message("System", "Connected")
    
    def on_message(self, client, userdata, msg):
        message = msg.payload.decode()
        self.add_message(msg.topic, message)
        if msg.topic == RECEIVE_TOPIC:
            self.root.after(0, self.update_sensor, message)
    
    def add_message(self, topic, message):
        timestamp = time.strftime("%H:%M:%S")
        self.messages_text.insert("end", f"[{timestamp}] {topic}: {message}\n")
        self.messages_text.see("end")
    
    def update_sensor(self, value):
        self.sensor_label.config(text=f"Sensor Value: {value}")
    
    def send_command(self):
        if not self.connected:
            self.add_message("System", "Not connected!")
            return
        command = self.command_entry.get()
        if command:
            self.client.publish(SEND_TOPIC, command)
            self.add_message("GUI Sent", command)
    
    def send_quick(self, command):
        self.command_entry.delete(0, "end")
        self.command_entry.insert(0, command)
        self.send_command()

if __name__ == "__main__":
    root = tk.Tk()
    app = MQTTGUI(root)
    root.mainloop()
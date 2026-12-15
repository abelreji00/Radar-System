import serial
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation

# Connect to Arduino
arduino = serial.Serial("COM3", 9600, timeout=0.1)

# Create polar plot
fig, ax = plt.subplots(subplot_kw={"projection": "polar"})

ax.set_theta_zero_location("E")
ax.set_theta_direction(1)
ax.set_thetamin(0)
ax.set_thetamax(180)
ax.set_ylim(0, 200)

ax.set_title("LIVE ULTRASONIC RADAR")

# Create empty radar point
radar_points = ax.scatter([], [], color="red", s=60)

# Update function
def update(frame):

    data = arduino.readline().decode("utf-8", errors="ignore").strip()
    print(data)
    

    if data:
        try:
            values = data.split(",")

            angle = int(values[0])
            distance = int(values[1])

            radian = np.radians(angle)

            if 0 < distance <=200:
                radar_points.set_offsets([[radian, distance]])
            else:
                radar_points.set_offsets(np.empty((0, 2)))

        except (ValueError, IndexError):
            pass

    return radar_points,

# Start animation
ani = FuncAnimation(
    fig,
    update,
    interval=20,
    blit=False,
    cache_frame_data=False
)

plt.show()

arduino.close()





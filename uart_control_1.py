import time
import pyb
import math
from pyb import UART
import sensor

orange_threshold = (40, 100, 20, 50, 0, 20)  # Threshold of ball
uart = UART(3, 19200)  # Using 3rd Serial, baudrate 19200

# Image center for QVGA (320x240)
x_center = 160
y_center = 120
ballcenterx = 170     # Desired aim point x (adjust as needed)
ballcentery = 150     # Desired aim point y

last_x = None
last_y = None
detection_count = 0
search_radius = 60
reset_limit = 10

sensor.reset()
sensor.set_pixformat(sensor.RGB565)
sensor.set_framesize(sensor.QVGA)
sensor.skip_frames(time=200)
sensor.set_auto_gain(False)
sensor.set_auto_whitebal(True)
clock = time.clock()

green_led = pyb.LED(2)

while True:
    clock.tick()
    img = sensor.snapshot()        # IMPORTANT: was commented, now fixed

    blobs = img.find_blobs([orange_threshold], pixels_threshold=1, area_threshold=1, merge=True)
    valid_blob = None

    if blobs:
        if last_x is None:         # first detection, take largest blob
            valid_blob = max(blobs, key=lambda b: b.pixels())
        else:
            filtered_blobs = []
            for b in blobs:
                dist_from_last = math.sqrt((b.cx() - last_x)**2 + (b.cy() - last_y)**2)
                if dist_from_last < search_radius:
                    filtered_blobs.append(b)

            if filtered_blobs:
                valid_blob = max(filtered_blobs, key=lambda b: b.pixels())

    if valid_blob:
        cx = valid_blob.cx()
        cy = valid_blob.cy()

        last_x = cx
        last_y = cy
        detection_count += 1

        if detection_count >= reset_limit:
            last_x = None
            last_y = None
            detection_count = 0

        dx = cx - ballcenterx
        dy = cy - ballcentery
        theta = math.degrees(math.atan2(dy, dx))
        if theta < 0:
            theta += 360
        # Convert to 0-360 degrees where 0° = right, 90° = up, etc.
        theta = round(theta)

        print(theta)

        output_data = str(theta)
        uart.write("<" + output_data + ">")

        # Visuals
        img.draw_rectangle(valid_blob.rect())

        print("Sent: " + output_data.strip())
        print("print")

    else:
        # No ball found – reset tracking
        detection_count = 0
        last_x = None
        last_y = None

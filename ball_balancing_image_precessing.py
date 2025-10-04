import cv2
import numpy as np
import time
import serial
import sys
import msvcrt  # Windows only

# --- camera setup ---
cap = cv2.VideoCapture(1)
if not cap.isOpened():
    raise RuntimeError("Could not open phone camera. Try a different index like 0 or 1")

win = "Ball Detection"

mx, my = -1, -1
def on_mouse(event, x, y, flags, param):
    global mx, my
    if event == cv2.EVENT_MOUSEMOVE:
        mx, my = x, y

# --- color mask setup for white ball in HSV ---
lower_white = np.array([0, 0, 200])
upper_white = np.array([180, 50, 255])
kernel = np.ones((5, 5), np.uint8)

# --- serial setup ---
# change COM port if needed
ser = serial.Serial(port="COM8", baudrate=115200, timeout=0.01)

cv2.namedWindow(win)
cv2.setMouseCallback(win, on_mouse)

print("Starting loop. Press q in the OpenCV window to quit")

cx = None
cy = None

try:
    while True:
        t0 = cv2.getTickCount()

        ret, frame = cap.read()
        if not ret:
            continue
        # original resolution: 640 x 480 (width x height)
        h, w = frame.shape[:2]   # h=480, w=640
        x_crop = (w - h) // 2    #x_crop=80
        y_crop = (w + h) // 2
        frame = frame[x_crop:h-x_crop, x_crop:h-x_crop]

        # hsv mask
        hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
        mask = cv2.inRange(hsv, lower_white, upper_white)
        mask = cv2.morphologyEx(mask, cv2.MORPH_OPEN, kernel)

        # find object and compute centroid
        contours, _ = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
        if contours:
            c = max(contours, key=cv2.contourArea)
            if cv2.contourArea(c) > 100:
                (fx, fy), fr = cv2.minEnclosingCircle(c)
                cx, cy = int(fx), int(fy)
                cv2.circle(frame, (cx, cy), int(fr), (0, 255, 0), 2)
                cv2.circle(frame, (cx, cy), 5, (0, 0, 255), -1)
                # send CSV "cx,cy\n"
                try:
                    ser.write(f"{cx},{cy}\n".encode("utf-8"))
                except serial.SerialException:
                    pass
        if 0 <= mx < frame.shape[1] and 0 <= my < frame.shape[0]:
            cv2.line(frame, (mx, 0), (mx, frame.shape[0] - 1), (255, 255, 255), 1)
            cv2.line(frame, (0, my), (frame.shape[1] - 1, my), (255, 255, 255), 1)
            cv2.putText(frame, f"({mx},{my})", (10, 50),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 0, 255), 2, cv2.LINE_AA)
            
        # read any replies from STM
        try:
            if ser.in_waiting > 0:
                line = ser.readline().decode("utf-8", errors="ignore").rstrip()
                if line:
                    print(f"received {line}")
                    time.sleep(0.002)
        except serial.SerialException:
            pass

        # optional manual command passthrough
        # type a line in the console then press Enter
        if msvcrt.kbhit():
            try:
                typed = sys.stdin.readline().strip()
                if typed:
                    ser.write((typed + "\n").encode("utf-8"))
                    time.sleep(0.1)
            except Exception:
                pass

        # timing and display
        t1 = cv2.getTickCount()
        dt = (t1 - t0) / cv2.getTickFrequency()
        fps = 1.0 / dt if dt > 0 else 0.0
        cv2.putText(frame, f"FPS {fps:.1f}", (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 1.0, (255, 0, 0), 2)

        cv2.imshow(win, frame)
        cv2.imshow("Mask", mask)

        if cv2.waitKey(1) & 0xFF == ord("q"):
            break

finally:
    cap.release()
    cv2.destroyAllWindows()
    try:
        ser.close()
    except Exception:
        pass

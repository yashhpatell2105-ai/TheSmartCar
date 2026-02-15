from cvzone.HandTrackingModule import HandDetector
import cv2
import serial
import time

cap = cv2.VideoCapture(0, cv2.CAP_DSHOW)  # Fixed index 0

if not cap.isOpened():
    print("Camera not opened")
    exit()

time.sleep(1)  

try:
    arduino = serial.Serial("COM8", 9600, timeout=1)
    time.sleep(2)  # Arduino reset time
    print("Arduino connected")
except:
    print("Arduino not connected")
    arduino = None


detector = HandDetector(maxHands=1)       

cv2.namedWindow("Falcon-2", cv2.WINDOW_NORMAL)
cv2.resizeWindow("Falcon-2", 640, 480)


while True:
    success, img = cap.read()

    if not success:
        print("Frame not received")
        continue

    img = cv2.flip(img, 1)

    hands, img = detector.findHands(img)

    if hands and arduino:
        fingers = detector.fingersUp(hands[0])
        

        if fingers == [0,0,0,0,0]:
            arduino.write(b'0')


        elif fingers == [0,1,0,0,0]:
            arduino.write(b'1')


        elif fingers == [0,1,1,0,0]:
            arduino.write(b'2')


        elif fingers == [0,1,1,1,0]:
            arduino.write(b'3')


        elif fingers == [0,1,1,1,1]:
            arduino.write(b'4')


        elif fingers == [1,1,1,1,1]:
            arduino.write(b'5')
            

    cv2.imshow("Falcon-2", img)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()


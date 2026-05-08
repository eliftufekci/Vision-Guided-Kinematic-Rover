import cv2
cap = cv2.VideoCapture("http://192.168.4.1:81/stream")

while True:
    ret, frame = cap.read()
    if not ret: continue
    cv2.imshow("Rover", frame)
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

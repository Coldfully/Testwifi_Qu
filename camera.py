import cv2
import serial

# ====================
# 配置
# ====================
ser = serial.Serial('COM7', 115200, timeout=2)  # 超时改长一点
cap = cv2.VideoCapture(0)

WIDTH = 32
HEIGHT = 24

print("摄像头已启动，按 q 退出")

while True:
    ret, frame = cap.read()
    if not ret:
        break

    # 缩小到极小
    img = cv2.resize(frame, (WIDTH, HEIGHT))

    # 转 RGB565
    send_data = []
    for y in range(HEIGHT):
        for x in range(WIDTH):
            b, g, r = img[y, x]
            r5 = r >> 3
            g6 = g >> 2
            b5 = b >> 3
            color = (r5 << 11) | (g6 << 5) | b5
            send_data.append(color & 0xff)
            send_data.append((color >> 8) & 0xff)

    # 【关键】发送少一点，延迟一点，让STM32能接收
    try:
        ser.write(send_data)
    except:
        pass

    cv2.imshow("Camera", img)
    if cv2.waitKey(100) & 0xFF == ord('q'):  # 延迟100ms，减轻压力
        break

cap.release()
ser.close()
cv2.destroyAllWindows()
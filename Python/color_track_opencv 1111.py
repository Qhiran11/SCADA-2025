import numpy as np
import cv2
import serial, time
import struct
import argparse
"""
arduino = serial.Serial('COM5', 9600,timeout=.1)
time.sleep(1)
"""
cap = cv2.VideoCapture(0)

def nothing(x):
      pass

cv2.namedWindow('result')
cv2.namedWindow('result2')

kernel = np.ones((5,5),np.uint8)

ret = cap.set(3,640)
ret = cap.set(4,480)

cv2.createTrackbar('H_min', 'result',0,255,nothing)
cv2.createTrackbar('H_max', 'result',27,255,nothing)
cv2.createTrackbar('S_min', 'result',54,255,nothing)
cv2.createTrackbar('S_max', 'result',252,255,nothing)
cv2.createTrackbar('V_min', 'result',150,255,nothing)
cv2.createTrackbar('V_max', 'result',255,255,nothing)
cv2.createTrackbar('B_min', 'result2',0,255,nothing)
cv2.createTrackbar('B_max', 'result2',238,255,nothing)
cv2.createTrackbar('G_min', 'result2',5,255,nothing)
cv2.createTrackbar('G_max', 'result2',57,255,nothing)
cv2.createTrackbar('R_min', 'result2',69,255,nothing)
cv2.createTrackbar('R_max', 'result2',255,255,nothing)
 
while(True):
    ret, frame = cap.read()

    frame = cv2.GaussianBlur(frame,(11,11),0)

    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)

    H_min = cv2.getTrackbarPos('H_min','result')
    H_max = cv2.getTrackbarPos('H_max','result')
    S_min = cv2.getTrackbarPos('S_min','result')
    S_max = cv2.getTrackbarPos('S_max','result')
    V_min = cv2.getTrackbarPos('V_min','result')
    V_max = cv2.getTrackbarPos('V_max','result')

    B_min = cv2.getTrackbarPos('B_min','result2')
    B_max = cv2.getTrackbarPos('B_max','result2')
    G_min = cv2.getTrackbarPos('G_min','result2')
    G_max = cv2.getTrackbarPos('G_max','result2')
    R_min = cv2.getTrackbarPos('R_min','result2')
    R_max = cv2.getTrackbarPos('R_max','result2')


    lower_yellow = np.array([H_min,S_min,V_min])
    upper_yellow = np.array([H_max,S_max,V_max])

    lower_2 = np.array([B_min,G_min,R_min])
    upper_2 = np.array([B_max,G_max,R_max])

    mask = cv2.inRange(hsv,lower_yellow,upper_yellow)
    mask2 = cv2.inRange(hsv,lower_2,upper_2)


    result = cv2.bitwise_and(frame,frame,mask = mask)
    result2 = cv2.bitwise_and(frame,frame,mask = mask2)

    mask = cv2.erode(mask,kernel,iterations=2)
    mask = cv2.dilate(mask,kernel,iterations=2)

    mask = cv2.dilate(mask,kernel,iterations=2)
    mask = cv2.erode(mask,kernel,iterations=2)

    mask2 = cv2.erode(mask2,kernel,iterations=2)
    mask2 = cv2.dilate(mask2,kernel,iterations=2)

    mask2 = cv2.dilate(mask2,kernel,iterations=2)
    mask2 = cv2.erode(mask2,kernel,iterations=2)

    cnts2 = cv2.findContours(mask2.copy(), cv2.RETR_EXTERNAL,
		cv2.CHAIN_APPROX_SIMPLE)[-2]

    center1 = None

    if(len(cnts2) > 0):
        c2 = max(cnts2,key=cv2.contourArea)
        ((x2,y2),radius2) = cv2.minEnclosingCircle(c2)

        M2 = cv2.moments(c2)
        center1 = (int(M2["m10"] / M2["m00"]), int(M2["m01"] / M2["m00"]))


        if radius2 > 5:
            cv2.circle(frame,(int(x2), int(y2)), int(radius2),(0, 255, 255), 2)
            cv2.circle(frame, center1, 3, (0, 0, 255), -1)
            cv2.putText(frame,"GAWANG", (center1[0]+10,center1[1]), cv2.FONT_HERSHEY_SIMPLEX, 0.4,(255, 255, 255),1)
            cv2.putText(frame,"("+str(center1[0])+","+str(center1[1])+")", (center1[0]+10,center1[1]+15), cv2.FONT_HERSHEY_SIMPLEX, 0.4,(0, 0, 255),1)


    cnts = cv2.findContours(mask.copy(), cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)[-2]
    center = None

    if(len(cnts) > 0):
        c = max(cnts,key=cv2.contourArea)
        ((x,y),radius) = cv2.minEnclosingCircle(c)

        M = cv2.moments(c)
        center = (int(M["m10"] / M["m00"]), int(M["m01"] / M["m00"]))

        if radius >5:
            cv2.circle(frame,(int(x), int(y)), int(radius),(0, 255, 255), 2)

            cv2.circle(frame, center, 3, (0, 0, 255), -1)
            cv2.putText(frame,"BOLA", (center[0]+10,center[1]), cv2.FONT_HERSHEY_SIMPLEX, 0.4,(255, 0, 0),1)
            cv2.putText(frame,"("+str(center[0])+","+str(center[1])+")", (center[0]+10,center[1]+15), cv2.FONT_HERSHEY_SIMPLEX, 0.4,(0, 0, 255),1)

    frameRZ = cv2.resize(frame,(320,240))
    maskRZ = cv2.resize(mask,(320,240))
    mask2RZ = cv2.resize(mask2,(320,240))
    resultRZ = cv2.resize(result,(320,240))
    result2RZ = cv2.resize(result2,(320,240))
  
    cv2.imshow('frame',frame)
    cv2.imshow('result',resultRZ)
    cv2.imshow('result2',result2RZ)
        
    if center is not None and center1 is None:
        bolax = int(center[0])/5
        bolay = int(center[1])/5
        #arduino.write(struct.pack('>BBBB',bolax,bolay,0,0))
    if center1 is not None and center is None:
        gawangx = int(center1[0])/5
        gawangy = int(center1[1])/5
        #arduino.write(struct.pack('>BBBB',0,0,gawangx,gawangy))
    if center is not None and center1 is not None:
        bolax = int(center[0])/5
        bolay = int(center[1])/5
        gawangx = int(center1[0])/5
        gawangy = int(center1[1])/5
        #arduino.write(struct.pack('>BBBB',bolax,bolay,gawangx,gawangy))
    
    #if center is None and center1 is None :
        #arduino.write(struct.pack('>BBBB',0,0,0,0))
    
    if cv2.waitKey(30) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()

import serial
import time
import csv
import matplotlib.pyplot as plt

port = input("COM port number: ")
groupName = "Group23"
baudRate = 9600

startTime = None
duration = 60

timeList = []
adcList = []
intensityList = []

ser = serial.Serial(port, baudRate, timeout =1)

print("waiting for data")

while True:
    data = ser.readline()

    currentTime = time.monotonic()

    if startTime is not None:
        if currentTime - startTime >= duration:
            break

    if not data:
        continue

    #check if is full data, incase missing one
    if not data.endswith(b"\n"):
        continue

    try:   
        dataString = data.decode().strip()
    except UnicodeError:
        continue

    dataList = dataString.split(",")

    if len(dataList) != 2:
        continue

    try:
        firstNum = int(dataList[0])
        secondNum = int (dataList[1])
    except ValueError:
        continue

        #ADC max is 1023
    if firstNum < 0 or firstNum > 1023:
        continue
        #max LED is 100%
    if secondNum < 0 or secondNum > 100:
        continue

    if startTime is None:
        startTime = currentTime
    passedTime = currentTime - startTime

    #save data into lists
    timeList.append(passedTime)
    adcList.append(firstNum)
    intensityList.append(secondNum)

    print(passedTime, firstNum, secondNum)

ser.close()

fileName = groupName + ".csv"

with open(fileName, "w", newline="")as file :
    writer = csv.writer(file)
    #column name
    writer.writerow(["Index", "Time(s)", "Intensity(%)", "ADC"])
    #write data in 
    for i in range(len(timeList)):
        writer.writerow([i + 1, round(timeList[i], 3),intensityList[i], adcList[i]])
print("CSV file saved")

#graph for LED intensity
plt.figure(1)
plt.plot(timeList, intensityList)
plt.title("LED Intensity vs Time")
plt.xlabel("Time (s)")
plt.ylabel("Intensity (%)")
plt.grid(True)

#graph for ADC
plt.figure(2)
plt.plot(timeList, adcList)
plt.title("ADC Reading vs Time")
plt.xlabel("Time (s)")
plt.ylabel("ADC Reading")
plt.grid(True)

plt.show()
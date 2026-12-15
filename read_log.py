with open("controller.log", "r") as file:
    for line in file:
        if "FAULT_DETECTED" in line:
            print("Fault detected:", line.strip())

        elif "RECOVERY_ACCEPTED" in line:
            print("Recovery successful:", line.strip())

        elif "RECOVERY_REJECTED" in line:
            print("Recovery failed:", line.strip())
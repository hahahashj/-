import serial
import serial.tools.list_ports

class com_manager:
    def __init__(self):
        self.com_class = None
        self.recv_count = 0
        self.send_count = 0
    def list_com(self):
        com_list = []
        for i in serial.tools.list_ports.comports():
            com_list.append(i.device)
        return com_list
    def open_com(self, com, baud, data, stop, verifi):
        stop_dic = {
            "1": serial.STOPBITS_ONE,
            "1.5": serial.STOPBITS_ONE_POINT_FIVE,
            "2": serial.STOPBITS_TWO
        }
        verifi_dic = {
            "None": serial.PARITY_NONE,
            "Even": serial.PARITY_EVEN,
            "Odd": serial.PARITY_ODD,
            "Mark": serial.PARITY_MARK,
            "Space": serial.PARITY_SPACE
        }
        self.com_class = serial.Serial(
            port=com,
            baudrate=baud,
            bytesize=data,
            stopbits=stop_dic[stop],
            parity=verifi_dic[verifi],
            timeout=0.1
        )
    def close_com(self):
        if self.com_class is not None and self.com_class.is_open:
            self.com_class.close()
            self.com_class = None
    def com_link(self):
        return self.com_class is not None and self.com_class.is_open
    def send_com(self, data:bytes):
        if self.com_link():
            send_bytes = self.com_class.write(data)
            self.send_count += send_bytes
            return self.send_count
        return 0
    def recv_com(self):
        if not self.com_link():
            return b''
        try:
            wait_bytes = self.com_class.in_waiting
            data = self.com_class.read(wait_bytes)
            self.recv_count += len(data)
            return data
        except(serial.SerialException):
            pass
        return b''
    def clear_count(self):
        self.recv_count = 0
        self.send_count = 0

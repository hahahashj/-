import tkinter as tk
from tkinter import ttk
import threading
import time
import queue
from collections import deque
import matplotlib
matplotlib.use('TkAgg')
import matplotlib.pyplot as plt
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
from matplotlib.figure import Figure
from serial_manager import com_manager
class mpu_ui:
    def __init__(self, main_ui, return_home_call=None):
        self.main_ui = main_ui
        self.return_home_call = return_home_call
        self.mpu_com = com_manager()
        self.recv_stop = False
        self.data_queue = queue.Queue(maxsize=200)
        self.history_data = {
            'origin_data': deque(maxlen=100),
            'filter_data': deque(maxlen=100),
            '时间轴': deque(maxlen=100)
        }
        self.create_mpu()
        self.recv_thread()
        self.refresh_chart()
    def create_mpu(self):
        top_line = tk.Frame(self.main_ui)
        top_line.pack(fill=tk.X, padx=5, pady=5)
        ttk.Button(top_line, text="返回主页", command=self.return_home).pack(side=tk.LEFT)
        set_frame = tk.Frame(top_line)
        set_frame.pack(side=tk.RIGHT)
        ttk.Label(set_frame, text="端口:").pack(side=tk.LEFT)
        self.com_var = tk.StringVar()
        self.com_down = ttk.Combobox(set_frame, textvariable=self.com_var, width=8)
        self.com_down.pack(side=tk.LEFT, padx=5)
        ttk.Label(set_frame, text="波特率:").pack(side=tk.LEFT, padx=(10, 0))
        self.baud_var = tk.StringVar(value="115200")
        baud_list = ["9600", "19200", "38400", "57600", "115200", "256000"]
        self.baud_down = ttk.Combobox(set_frame, textvariable=self.baud_var, values=baud_list, width=8)
        self.baud_down.pack(side=tk.LEFT, padx=5)
        self.switch_button = ttk.Button(set_frame, text="打开串口", command=self.switch_com)
        self.switch_button.pack(side=tk.LEFT, padx=5)
        ttk.Button(set_frame, text="刷新", command=self.refresh_com).pack(side=tk.LEFT)
        self.refresh_com()
        main_frame = tk.Frame(self.main_ui)
        main_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)
        self.chart_frame = tk.Frame(main_frame)
        self.chart_frame.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)
        self.create_chart()
        var_frame = ttk.LabelFrame(main_frame, text="参数调节")
        var_frame.pack(side=tk.RIGHT, fill=tk.Y, padx=(5, 0))
        self.create_slider(var_frame, "q_a", 0, 0.01, 0.0001)
        self.create_slider(var_frame, "q_b", 0, 0.01, 0.0001)
        self.create_slider(var_frame, "r_m", 0, 0.5, 0.01)
    def create_chart(self):
        self.picture = Figure(figsize=(5, 4), dpi=100)
        self.picture.subplots_adjust(left=0.08, right=0.95, top=0.95, bottom=0.1)
        self.ax = self.picture.add_subplot(111)
        self.ax.set_title("posture angle")
        self.ax.set_ylabel("angle")
        self.ax.set_xlabel("time")
        self.line_origin_data, = self.ax.plot([], [], 'b-', label='origin_data', linewidth=1)
        self.line_filter_data, = self.ax.plot([], [], 'r-', label='filter_data', linewidth=1)
        self.ax.legend(loc='upper right')
        self.canvas = FigureCanvasTkAgg(self.picture, master=self.chart_frame)
        self.canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)
    def create_slider(self, main_ui, var, min, max, init_value):
        frame = tk.Frame(main_ui)
        frame.pack(fill=tk.X, pady=8, padx=10)
        ttk.Label(frame, text=var, width=4).pack(side=tk.LEFT)
        var_value = tk.DoubleVar(value=init_value)
        slider = ttk.Scale(frame, from_=min, to=max, variable=var_value, orient=tk.HORIZONTAL, length=150, command=lambda value, name=var: self.send_timely(name, float(value)))
        slider.pack(side=tk.LEFT, padx=5)
        value_label = ttk.Label(frame, textvariable=var_value, width=10)
        value_label.pack(side=tk.LEFT)
        if var == "q_a":
            self.angle_val = var_value
        elif var == "q_b":
            self.bias_val = var_value
        elif var == "r_m":
            self.measure_val = var_value
        if not hasattr(self, 'last_time'):
            self.last_time = {}
        self.last_time[var] = 0
    def send_timely(self, var, value):
        current_time = time.time() * 1000
        if current_time - self.last_time.get(var, 0) < 50:
            return
        if not self.mpu_com.com_link():
            print("串口未连接")
            return
        var_format = f"SET_{var.upper()}:{value:.4f}\n"
        print(var_format)
        try:
            self.mpu_com.send_com(var_format.encode('utf-8'))
            self.last_time[var] = current_time
        except Exception as e:
            print(f"发送失败: {e}")
    # def send_var(self, var, value):
    #     if not self.mpu_com.com_link():
    #         return
    #     cmd = f"SET_{var.upper()}:{value:.2f}\n"
    #     try:
    #         self.mpu_com.send_com(cmd.encode('utf-8'))
    #     except Exception as e:
    #         print(f"发送失败: {e}")
    def refresh_com(self):
        try:
            com_list = self.mpu_com.list_com()
            self.com_down['values'] = com_list
            if com_list and self.com_var.get() not in com_list:
                self.com_var.set(com_list[0])
        except Exception:
            pass
    def switch_com(self):
        if self.mpu_com.com_link():
            self.mpu_com.close_com()
            self.switch_button.config(text="打开串口")
        else:
            port = self.com_var.get()
            if not port:
                return
            try:
                self.mpu_com.open_com(com=port, baud=self.baud_var.get(), data=8, stop="1", verifi="None")
                self.switch_button.config(text="关闭串口")
            except Exception as e:
                print(f"打开失败: {e}")
    def recv_thread(self):
        self.recv = threading.Thread(target=self.recv_cycle, daemon=True)
        self.recv.start()
    def recv_cycle(self):
        while not self.recv_stop:
            if self.mpu_com.com_link():
                try:
                    if self.mpu_com.com_class.in_waiting:
                        line = self.mpu_com.com_class.readline()
                        self.decode_data(line)
                except Exception:
                    pass
            time.sleep(0.01)
    def decode_data(self, ori_byte):
        try:
            text = ori_byte.decode('utf-8').strip()
            if not text:
                return
            decode_val = text.split(',')
            if len(decode_val) != 2:
                return
            origin_data, filter_data = map(float, decode_val)
            self.data_queue.put_nowait((origin_data, filter_data))
        except ValueError:
            pass
    def refresh_chart(self):
        try:
            while not self.data_queue.empty():
                origin_data, filter_data = self.data_queue.get_nowait()
                if self.history_data['时间轴']:
                    new_time = self.history_data['时间轴'][-1] + 1
                else:
                    new_time = 0
                self.history_data['时间轴'].append(new_time)
                self.history_data['origin_data'].append(origin_data)
                self.history_data['filter_data'].append(filter_data)
        except queue.Empty:
            pass
        if self.history_data['时间轴']:
            t = list(self.history_data['时间轴'])
            self.line_origin_data.set_data(t, list(self.history_data['origin_data']))
            self.line_filter_data.set_data(t, list(self.history_data['filter_data']))
            self.ax.relim()
            self.ax.autoscale_view()
            self.canvas.draw_idle()
        self.main_ui.after(50, self.refresh_chart)
    def return_home(self):
        if self.return_home_call:
            self.return_home_call()
    def exit_mpu(self):
        self.recv_stop = True
        if self.recv.is_alive():
            self.recv.join(timeout=0.5)
        self.mpu_com.close_com()
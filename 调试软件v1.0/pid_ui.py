import tkinter as tk
from tkinter import ttk
import threading
import time
from serial_manager import com_manager
class BalanceUI:
    def __init__(self, parent, return_home_callback=None):
        self.parent = parent
        self.return_home_callback = return_home_callback
        self.com = com_manager()
        self.recv_stop = False
        self.last_send_time = {}
        self.create_ui()
        self.start_recv_thread()
    def create_ui(self):
        top_bar = tk.Frame(self.parent)
        top_bar.pack(fill=tk.X, padx=5, pady=5)
        ttk.Button(top_bar, text="返回主页", command=self.return_home).pack(side=tk.LEFT)
        com_frame = tk.Frame(top_bar)
        com_frame.pack(side=tk.RIGHT)
        ttk.Label(com_frame, text="端口:").pack(side=tk.LEFT)
        self.port_var = tk.StringVar()
        self.port_cb = ttk.Combobox(com_frame, textvariable=self.port_var, width=8)
        self.port_cb.pack(side=tk.LEFT, padx=5)
        ttk.Label(com_frame, text="波特率:").pack(side=tk.LEFT)
        self.baud_var = tk.StringVar(value="115200")
        baud_list = ["9600", "19200", "38400", "57600", "115200", "256000"]
        self.baud_cb = ttk.Combobox(com_frame, textvariable=self.baud_var, values=baud_list, width=8)
        self.baud_cb.pack(side=tk.LEFT, padx=5)
        self.open_btn = ttk.Button(com_frame, text="打开串口", command=self.toggle_com)
        self.open_btn.pack(side=tk.LEFT, padx=5)
        ttk.Button(com_frame, text="刷新", command=self.refresh_ports).pack(side=tk.LEFT)
        self.refresh_ports()
        main_frame = tk.Frame(self.parent)
        main_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)
        left_canvas = tk.Canvas(main_frame, width=300, highlightthickness=0)
        left_scrollbar = ttk.Scrollbar(main_frame, orient=tk.VERTICAL, command=left_canvas.yview)
        self.slider_frame = tk.Frame(left_canvas)
        self.slider_frame.bind("<Configure>", lambda e: left_canvas.configure(scrollregion=left_canvas.bbox("all")))
        left_canvas.create_window((0, 0), window=self.slider_frame, anchor=tk.NW)
        left_canvas.configure(yscrollcommand=left_scrollbar.set)
        left_canvas.pack(side=tk.LEFT, fill=tk.BOTH, expand=False)
        left_scrollbar.pack(side=tk.LEFT, fill=tk.Y)
        right_frame = tk.Frame(main_frame)
        right_frame.pack(side=tk.LEFT, fill=tk.BOTH, expand=True, padx=(5, 0))
        send_frame = ttk.LabelFrame(right_frame, text="发送命令")
        send_frame.pack(fill=tk.BOTH, expand=True, pady=(0, 2))
        self.send_text = tk.Text(send_frame, wrap=tk.WORD, state='disabled', height=6)
        self.send_text.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)
        ttk.Button(send_frame, text="清空", command=lambda: self.clear_text(self.send_text)).pack(pady=(0, 5))
        recv_frame = ttk.LabelFrame(right_frame, text="接收数据")
        recv_frame.pack(fill=tk.BOTH, expand=True, pady=(2, 0))
        self.recv_text = tk.Text(recv_frame, wrap=tk.WORD, state='disabled', height=6)
        self.recv_text.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)
        ttk.Button(recv_frame, text="清空", command=lambda: self.clear_text(self.recv_text)).pack(pady=(0, 5))
        self.create_balance_sliders()
    def create_balance_sliders(self):
        groups = [
            ("直立环", ("balance_kp", 0, -10, -3),
                       ("balance_ki", 0, -1, -0.01),
                       ("balance_kd", 0, -50, -1)),
            ("速度环", ("velocity_kp", 0, -2, -0.1),
                       ("velocity_ki", 0, -1, -0.01),
                       ("velocity_kd", 0, -5, 0)),
            ("转向环", ("turn_kp", 0, 50, 10),
                       ("turn_ki", 0, 2, 0.1),
                       ("turn_kd", 0, 2, 0))]
        for group_name, *params_list in groups:
            group_frame = ttk.LabelFrame(self.slider_frame, text=group_name)
            group_frame.pack(fill=tk.X, padx=5, pady=5)
            for param in params_list:
                name, min_val, max_val, init_val = param
                self.create_slider(group_frame, name, min_val, max_val, init_val)
    def create_slider(self, parent, name, min_val, max_val, init_val):
        frame = tk.Frame(parent)
        frame.pack(fill=tk.X, pady=3, padx=5)
        ttk.Label(frame, text=name.upper(), width=12).pack(side=tk.LEFT)
        var = tk.DoubleVar(value=init_val)
        slider = ttk.Scale(frame, from_=min_val, to=max_val, variable=var,
                           orient=tk.HORIZONTAL, length=150,
                           command=lambda v, n=name: self.on_slider_change(n, float(v)))
        slider.pack(side=tk.LEFT, padx=5)
        ttk.Label(frame, textvariable=var, width=6).pack(side=tk.LEFT)
        if not hasattr(self, 'slider_vars'):
            self.slider_vars = {}
        self.slider_vars[name] = var
        self.last_send_time[name] = 0
    def on_slider_change(self, name, value):
        now = time.time() * 1000
        if now - self.last_send_time.get(name, 0) < 50:
            return
        if not self.com.com_link():
            print("串口未打开")
            return
        cmd = f"SET_{name.upper()}:{value:.2f}\n"
        try:
            self.com.send_com(cmd.encode('utf-8'))
            self.last_send_time[name] = now
            self.show_send(cmd.strip())
        except Exception as e:
            print(f"发送失败: {e}")
    def show_send(self, text):
        self.parent.after(0, self._append_text, self.send_text, text)
    def _append_text(self, widget, text):
        widget.configure(state='normal')
        widget.insert(tk.END, text + '\n')
        widget.see(tk.END)
        widget.configure(state='disabled')
    def clear_text(self, widget):
        widget.configure(state='normal')
        widget.delete('1.0', tk.END)
        widget.configure(state='disabled')
    def refresh_ports(self):
        try:
            ports = self.com.list_com()
            self.port_cb['values'] = ports
            if ports and self.port_var.get() not in ports:
                self.port_var.set(ports[0])
        except Exception:
            pass
    def toggle_com(self):
        if self.com.com_link():
            self.com.close_com()
            self.open_btn.config(text="打开串口")
        else:
            port = self.port_var.get()
            if not port:
                return
            try:
                self.com.open_com(com=port, baud=self.baud_var.get(), data=8, stop="1", verifi="None")
                self.open_btn.config(text="关闭串口")
            except Exception as e:
                print(f"打开失败: {e}")
    def start_recv_thread(self):
        self.recv_thread = threading.Thread(target=self.recv_loop, daemon=True)
        self.recv_thread.start()
    def recv_loop(self):
        while not self.recv_stop:
            if self.com.com_link():
                try:
                    if self.com.com_class.in_waiting:
                        line = self.com.com_class.readline()
                        self.show_recv(line)
                except Exception:
                    pass
            time.sleep(0.01)
    def show_recv(self, data):
        try:
            text = data.decode('utf-8', errors='replace').strip()
            if text:
                print(text)
                self.parent.after(0, self._append_text, self.recv_text, text)
        except Exception:
            pass
    def return_home(self):
        if self.return_home_callback:
            self.return_home_callback()
    def exit(self):
        self.recv_stop = True
        if self.recv_thread.is_alive():
            self.recv_thread.join(timeout=0.5)
        self.com.close_com()

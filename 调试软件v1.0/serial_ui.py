import tkinter as tk
from tkinter import ttk, messagebox, scrolledtext
import threading
import time
from serial_manager import com_manager

class com_ui:
    def __init__(self, main_ui, return_home_call=None):
        self.main_ui = main_ui
        self.return_home_call = return_home_call
        self.com_man = com_manager()
        self.recv_stop = False
        self.create_set()
        self.create_recv()
        self.create_send()
        self.create_status()
        self.refresh_com_list()
        self.start_recv_thread()
    def create_set(self):
        set_frame = ttk.LabelFrame(self.main_ui, text="串口设置")
        set_frame.pack(fill=tk.X, padx=5, pady=5)
        line_1 = tk.Frame(set_frame)
        line_1.pack(fill=tk.X, padx=5, pady=2)
        ttk.Label(line_1, text="串口号:").pack(side=tk.LEFT)
        self.com_var = tk.StringVar()
        self.com_down_frame = ttk.Combobox(line_1, textvariable=self.com_var, width=8)
        self.com_down_frame.pack(side=tk.LEFT, padx=5)
        ttk.Label(line_1, text="波特率:").pack(side=tk.LEFT, padx=(10, 0))
        self.buad_var = tk.StringVar(value="115200")
        buad_list = ["9600", "14400", "19200", "38400", "57600", "115200", "256000"]
        self.baud_down_frame = ttk.Combobox(line_1, textvariable=self.buad_var, values=buad_list, width=10)
        self.baud_down_frame.pack(side=tk.LEFT, padx=5)
        ttk.Label(line_1, text="数据位:").pack(side=tk.LEFT, padx=(10, 0))
        self.data_var = tk.StringVar(value="8")
        self.data_down_frame = ttk.Combobox(line_1, textvariable=self.data_var, values=["5", "6", "7", "8"], width=4)
        self.data_down_frame.pack(side=tk.LEFT, padx=5)
        ttk.Label(line_1, text="停止位:").pack(side=tk.LEFT, padx=(10, 0))
        self.stop_var = tk.StringVar(value="1")
        self.stop_down_frame = ttk.Combobox(line_1, textvariable=self.stop_var, values=["1", "1.5", "2"], width=4)
        self.stop_down_frame.pack(side=tk.LEFT, padx=5)
        ttk.Label(line_1, text="校验位:").pack(side=tk.LEFT, padx=(10, 0))
        self.varifi_var = tk.StringVar(value="None")
        self.varifi_down_frame = ttk.Combobox(line_1, textvariable=self.varifi_var, values=["None", "Even", "Odd", "Mark", "Space"], width=6)
        self.varifi_down_frame.pack(side=tk.LEFT, padx=5)
        line_2 = tk.Frame(set_frame)
        line_2.pack(fill=tk.X, padx=5, pady=5)
        self.switch_button = ttk.Button(line_2, text="打开串口", command=self.switch_status)
        self.switch_button.pack(side=tk.LEFT, padx=5)
        self.refresh_button = ttk.Button(line_2, text="刷新串口", command=self.refresh_com_list)
        self.refresh_button.pack(side=tk.LEFT, padx=5)
        self.clear_button = ttk.Button(line_2, text="清空计数", command=self.clear_r_s_count)
        self.clear_button.pack(side=tk.LEFT, padx=5)
        self.return_button = ttk.Button(line_2, text="返回主页", command=self.return_home)
        self.return_button.pack(side=tk.LEFT, padx=5)
    def create_recv(self):
        recv_frame = ttk.LabelFrame(self.main_ui, text="数据接收")
        recv_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=(0,5))
        option_line = tk.Frame(recv_frame)
        option_line.pack(fill=tk.X, padx=5, pady=2)
        self.recv_text_frame = scrolledtext.ScrolledText(option_line, wrap=tk.WORD, state='disabled')
        self.recv_text_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)
        self.show_mode = tk.StringVar(value="ASCII")
        ttk.Radiobutton(option_line, text="ASCII", variable=self.show_mode, value="ASCII").pack(side=tk.LEFT)
        ttk.Radiobutton(option_line, text="HEX", variable=self.show_mode, value="HEX").pack(side=tk.LEFT, padx=10)
        ttk.Button(option_line, text="清空接收区", command=self.clear_recv).pack(side=tk.RIGHT)
    def clear_recv(self):
        self.recv_text_frame.configure(state='normal')
        self.recv_text_frame.delete('1.0', tk.END)
        self.recv_text_frame.configure(state='disabled')
    def show_recv_data(self, data: bytes):
        if not data:
            return
        if self.show_mode.get() == "ASCII":
            try:
                text = data.decode('utf-8')
            except UnicodeDecodeError:
                text = data.decode('latin-1')
        else:
            text = ' '.join(f'{b:02X}' for b in data) + ' '
        self.recv_text_frame.configure(state='normal')
        self.recv_text_frame.insert(tk.END, text)
        self.recv_text_frame.see(tk.END)
        self.recv_text_frame.configure(state='disabled')
    def create_send(self):
        send_frame = ttk.LabelFrame(self.main_ui, text="数据发送")
        send_frame.pack(fill=tk.X, padx=5, pady=(0, 5))
        self.send_text_frame = scrolledtext.ScrolledText(send_frame, height=5)
        self.send_text_frame.pack(fill=tk.X, padx=5, pady=5)
        button_line = tk.Frame(send_frame)
        button_line.pack(fill=tk.X, padx=5, pady=2)
        self.send_mode = tk.StringVar(value="ASCII")
        ttk.Radiobutton(button_line, text="ASCII", variable=self.send_mode, value="ASCII").pack(side=tk.LEFT)
        ttk.Radiobutton(button_line, text="HEX", variable=self.send_mode, value="HEX").pack(side=tk.LEFT, padx=10)
        ttk.Button(button_line, text="发送", command=self.send_data).pack(side=tk.LEFT, padx=20)
        ttk.Button(button_line, text="清空发送区", command=self.clear_send).pack(side=tk.LEFT)
    def send_data(self):
        if not self.com_man.com_link():
            messagebox.showwarning("警告", "串口未打开")
            return
        ori_text = self.send_text_frame.get("1.0", tk.END).strip()
        if not ori_text:
            return
        try:
            if self.send_mode.get() == "ASCII":
                data = (ori_text + '\n').encode('utf-8')
            else:
                hex_str = ori_text.replace(' ', '')
                if len(hex_str) % 2 != 0:
                    messagebox.showerror("错误", "HEX 格式错误：字符数应为偶数")
                    return
                data = bytes.fromhex(hex_str)
            self.com_man.send_com(data)
            self.update_status()
        except Exception as e:
            messagebox.showerror("发送失败", str(e))
    def clear_send(self):
        self.send_text_frame.delete("1.0", tk.END)
    def create_status(self):
        status_frame = tk.Frame(self.main_ui)
        status_frame.pack(fill=tk.X, padx=5, pady=(0, 5))
        self.link_status_label = ttk.Label(status_frame, text="未连接", foreground="red")
        self.link_status_label.pack(side=tk.LEFT)
        self.r_s_count_label = ttk.Label(status_frame, text="Rx:0  Tx:0")
        self.r_s_count_label.pack(side=tk.RIGHT)
    def update_status(self):
        if self.com_man.com_link():
            self.link_status_label.config(text=f"已连接 {self.com_man.com_class.port}", foreground="green")
        else:
            self.link_status_label.config(text="未连接", foreground="red")
        self.r_s_count_label.config(text=f"Rx:{self.com_man.recv_count}  Tx:{self.com_man.send_count}")
    def clear_r_s_count(self):
        self.com_man.clear_count()
        self.update_status()
    def switch_status(self):
        if self.com_man.com_link():
            self.com_man.close_com()
            self.switch_button.config(text="打开串口")
            self.update_status()
        else:
            try:
                port = self.com_var.get()
                if not port:
                    messagebox.showwarning("警告", "请选择串口")
                    return
                self.com_man.open_com(
                    com=port,
                    baud=self.buad_var.get(),
                    data=int(self.data_var.get()),
                    stop=self.stop_var.get(),
                    verifi=self.varifi_var.get()
                )
                self.switch_button.config(text="关闭串口")
                self.update_status()
            except Exception as e:
                messagebox.showerror("打开串口失败", str(e))
    def refresh_com_list(self):
        try:
            com_list = self.com_man.list_com()
            self.com_down_frame['values'] = com_list
            current_com = self.com_var.get()
            if current_com not in com_list and com_list:
                self.com_var.set(com_list[0])
            elif not com_list:
                self.com_var.set('')
        except Exception:
            pass
        if not self.recv_stop:
            self.main_ui.after(2000, self.refresh_com_list)
    def manual_refresh_com_list(self):
        self.refresh_com_list()
    def start_recv_thread(self):
        self.recv_thread = threading.Thread(target=self.recv_cycle, daemon=True)
        self.recv_thread.start()
    def recv_cycle(self):
        while not self.recv_stop:
            if self.com_man.com_link():
                data = self.com_man.recv_com()
                if data:
                    self.main_ui.after(0, self.show_recv_data, data)
            time.sleep(0.05)
    def return_home(self):
        if self.return_home_call:
            self.return_home_call()
    def exit_com(self):
        self.recv_stop = True
        if self.recv_thread.is_alive():
            self.recv_thread.join(timeout=0.5)
        self.com_man.close_com()

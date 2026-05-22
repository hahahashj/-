import tkinter as tk
from tkinter import ttk
from kalman_ui import mpu_ui
from serial_ui import com_ui
from pid_ui import BalanceUI
class home_manager:
    def __init__(self, main_ui):
        self.main = main_ui
        main_ui.title("原神牛福")
        main_ui.geometry("1050x750")
        main_ui.resizable(False, False)
        self.notebook = ttk.Notebook(main_ui)
        self.notebook.pack(fill=tk.BOTH, expand=True)
        self.home_page = tk.Frame(self.notebook)
        self.notebook.add(self.home_page, text="主页")
        self.com_page = tk.Frame(self.notebook)
        self.notebook.add(self.com_page, text="串口助手")
        self.mpu_page = tk.Frame(self.notebook)
        self.notebook.add(self.mpu_page, text="kalman滤波参数调节")
        self.pid_page = tk.Frame(self.notebook)
        self.notebook.add(self.pid_page, text="pid参数调节")
        self.background_color = "#f0f4f8"
        self.main_color = "#2c3e50"
        self.button_color = "#3498db"
        self.button_word_color = "white"
        main_ui.configure(bg=self.background_color)
        style = ttk.Style()
        style.theme_use('clam')
        style.configure('title_1.TLabel',
                        font=('微软雅黑', 18, 'bold'),
                        foreground=self.main_color,
                        background=self.background_color)
        style.configure('title_2.TLabel',
                        font=('微软雅黑', 10),
                        foreground='#7f8c8d',
                        background=self.background_color)
        style.configure('main_button.TButton',
                        font=('微软雅黑', 11, 'bold'),
                        foreground=self.button_word_color,
                        background=self.button_color,
                        borderwidth=0,
                        focusthickness=0,
                        padding=(20, 10))
        style.map('main_button.TButton',
                  background=[('active', '#2980b9')],
                  foreground=[('active', 'white')])
        self.create_main_page()
        self.create_com_page()
        self.create_mpu_page()
        self.create_pid_page()
        main_ui.protocol("WM_DELETE_WINDOW", self.exit_home)
    def create_main_page(self):
        main_frame = tk.Frame(self.home_page, bg=self.background_color)
        main_frame.pack(expand=True, fill=tk.BOTH)
        self.icon_label = tk.Label(
            main_frame,
            text="⚙️",
            font=('Segoe UI Emoji', 48),
            bg=self.background_color
        )
        self.icon_label.pack(pady=(20, 5))
        self.title_label = ttk.Label(main_frame, text="串口工具集", style='title_1.TLabel')
        self.title_label.pack()
        self.vice_title_label = ttk.Label(main_frame, text="调试·监控·参数调节", style='title_2.TLabel')
        self.vice_title_label.pack(pady=(5, 20))
        self.com_button = ttk.Button(
            main_frame,
            text="🔌  打开串口调试助手",
            style='main_button.TButton',
            command=self.switch_com
        )
        self.com_button.pack(pady=5)
        self.mpu_button = ttk.Button(
            main_frame,
            text="打开滤波分析仪",
            style='main_button.TButton',
            command=self.switch_mpu
        )
        self.mpu_button.pack(pady=5)
        self.mpu_button = ttk.Button(
            main_frame,
            text="打开pid参数调节",
            style='main_button.TButton',
            command=self.switch_pid
        )
        self.mpu_button.pack(pady=5)
        self.version_label = ttk.Label(
            main_frame,
            text="v1.0  ComSoft",
            style='title_2.TLabel'
        )
        self.version_label.pack(side=tk.BOTTOM, pady=(10, 15))
        self.com_window = None
    def create_com_page(self):
        self.com_class = com_ui(self.com_page, return_home_call=self.switch_home)
    def create_mpu_page(self):
        self.mpu_class = mpu_ui(self.mpu_page, return_home_call=self.switch_home)
    def create_pid_page(self):
        self.pid_class = BalanceUI(self.pid_page, return_home_callback=self.switch_home)
    def switch_pid(self):
        self.notebook.select(self.pid_page)
    def switch_mpu(self):
        self.notebook.select(self.mpu_page)
    def switch_com(self):
        self.notebook.select(self.com_page)
    def switch_home(self):
        self.notebook.select(self.home_page)
    def close_com(self, window, com):
        com.exit_com()
        window.destroy()
        self.com_window = None
    def exit_home(self):
        if hasattr(self, 'com_class') and self.com_class is not None:
            self.com_class.exit_com()
        self.main.destroy()
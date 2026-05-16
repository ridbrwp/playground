import tkinter as tk
import tkinter.font as tf
import math
import time
import winsound
import threading

WORK_MIN = 25
SHORT_BREAK_MIN = 5
LONG_BREAK_MIN = 15
CYCLES_BEFORE_LONG_BREAK = 4

PINK = "#e2979c"
RED = "#e7305b"
GREEN = "#9bdeac"
YELLOW = "#f7f5dd"
FONT_NAME = "Microsoft YaHei"


class PomodoroTimer:
    def __init__(self):
        self.window = tk.Tk()
        self.window.title("番茄钟")
        self.window.config(padx=20, pady=20, bg=YELLOW)
        self.window.resizable(False, False)
        self.window.protocol("WM_DELETE_WINDOW", self._on_close)

        self.timer_running = False
        self.timer_paused = False
        self.after_id = None
        self.remaining_seconds = WORK_MIN * 60
        self.session_count = 0
        self.current_mode = "work"

        self._setup_ui()
        self._update_display()

    def _setup_ui(self):
        # 模式标签
        self.mode_label = tk.Label(
            text="[ 工作时间 ]",
            fg=GREEN,
            bg=YELLOW,
            font=(FONT_NAME, 28, "bold"),
        )
        self.mode_label.grid(row=0, column=1, pady=(0, 10))

        # Canvas 画布 — 进度环 + 时间
        self.canvas_size = 300
        self.canvas = tk.Canvas(
            width=self.canvas_size,
            height=self.canvas_size,
            bg=YELLOW,
            highlightthickness=0,
        )
        self.canvas.grid(row=1, column=1, pady=10)

        self.canvas.create_oval(
            10, 10, self.canvas_size - 10, self.canvas_size - 10,
            width=6, outline=GREEN, tags="bg_circle",
        )
        self.progress_arc = self.canvas.create_arc(
            10, 10, self.canvas_size - 10, self.canvas_size - 10,
            start=90, extent=0, width=6, outline=RED,
            style="arc", tags="progress",
        )
        self.time_text = self.canvas.create_text(
            self.canvas_size / 2, self.canvas_size / 2 - 8,
            text="25:00", fill=GREEN,
            font=(FONT_NAME, 42, "bold"), tags="time",
        )

        # 按钮框架
        btn_frame = tk.Frame(bg=YELLOW)
        btn_frame.grid(row=2, column=1, pady=10)

        btn_style = {
            "font": (FONT_NAME, 12, "bold"),
            "width": 8,
            "padx": 6,
            "pady": 4,
        }

        self.start_btn = tk.Button(
            btn_frame, text="开始", command=self.start_timer,
            bg=GREEN, fg="white", activebackground="#7bc48f", **btn_style
        )
        self.start_btn.grid(row=0, column=0, padx=5)

        self.pause_btn = tk.Button(
            btn_frame, text="暂停", command=self.pause_timer, state="disabled",
            bg="#f0c040", fg="white", activebackground="#d4a820", **btn_style
        )
        self.pause_btn.grid(row=0, column=1, padx=5)

        self.reset_btn = tk.Button(
            btn_frame, text="重置", command=self.reset_timer,
            bg="#cccccc", fg="white", activebackground="#aaaaaa", **btn_style
        )
        self.reset_btn.grid(row=0, column=2, padx=5)

        self.skip_btn = tk.Button(
            btn_frame, text="跳过", command=self.skip_timer,
            bg=PINK, fg="white", activebackground="#d4818b", **btn_style
        )
        self.skip_btn.grid(row=0, column=3, padx=5)

        # 完成标记（番茄点）
        self.marks_label = tk.Label(
            text="", fg=GREEN, bg=YELLOW,
            font=(FONT_NAME, 16, "bold"),
        )
        self.marks_label.grid(row=3, column=1, pady=(10, 5))

        # 置顶复选框
        self.always_on_top = tk.BooleanVar(value=False)
        tk.Checkbutton(
            self.window, text="窗口置顶", variable=self.always_on_top,
            command=self._toggle_topmost,
            bg=YELLOW, font=(FONT_NAME, 10),
            activebackground=YELLOW,
        ).grid(row=4, column=1, pady=(0, 5))

    def _toggle_topmost(self):
        self.window.attributes("-topmost", self.always_on_top.get())

    def _on_close(self):
        if self.timer_running:
            self.timer_running = False
            if self.after_id:
                self.window.after_cancel(self.after_id)
        self.window.destroy()

    def start_timer(self):
        if not self.timer_running:
            self.timer_running = True
            self.timer_paused = False
            self.start_btn.config(state="disabled")
            self.pause_btn.config(state="normal")
            self.skip_btn.config(state="normal")
            self._countdown()

    def pause_timer(self):
        if self.timer_running and not self.timer_paused:
            self.timer_paused = True
            if self.after_id:
                self.window.after_cancel(self.after_id)
            self.pause_btn.config(text="继续")
        elif self.timer_running and self.timer_paused:
            self.timer_paused = False
            self.pause_btn.config(text="暂停")
            self._countdown()

    def reset_timer(self):
        self.timer_running = False
        self.timer_paused = False
        if self.after_id:
            self.window.after_cancel(self.after_id)
            self.after_id = None

        self.remaining_seconds = WORK_MIN * 60
        self.current_mode = "work"
        self.mode_label.config(text="[ 工作时间 ]", fg=GREEN)
        self.canvas.itemconfig("time", fill=GREEN)
        self.marks_label.config(text="")
        self.start_btn.config(state="normal")
        self.pause_btn.config(text="暂停", state="disabled")
        self.skip_btn.config(state="disabled")
        self._update_display()

    def skip_timer(self):
        if self.timer_running:
            self.timer_running = False
            if self.after_id:
                self.window.after_cancel(self.after_id)
                self.after_id = None
        self._advance_phase()

    def _countdown(self):
        if not self.timer_running or self.timer_paused:
            return

        if self.remaining_seconds <= 0:
            self.timer_running = False
            self._play_sound()
            if self.current_mode == "work":
                self.session_count += 1
            self._advance_phase()
            self._update_marks()
            return

        self.remaining_seconds -= 1
        self._update_display()
        self.after_id = self.window.after(1000, self._countdown)

    def _advance_phase(self):
        if self.current_mode == "work":
            if self.session_count > 0 and self.session_count % CYCLES_BEFORE_LONG_BREAK == 0:
                self.current_mode = "long_break"
                self.remaining_seconds = LONG_BREAK_MIN * 60
                self.mode_label.config(text="[ 长休息 ]", fg=RED)
            else:
                self.current_mode = "short_break"
                self.remaining_seconds = SHORT_BREAK_MIN * 60
                self.mode_label.config(text="[ 短休息 ]", fg=PINK)
        else:
            self.current_mode = "work"
            self.remaining_seconds = WORK_MIN * 60
            self.mode_label.config(text="[ 工作时间 ]", fg=GREEN)
            count = self.session_count % CYCLES_BEFORE_LONG_BREAK
            self.marks_label.config(
                text="已完成: {} 个番茄".format(self.session_count) if self.session_count else ""
            )

        self.canvas.itemconfig("time", fill={
            "work": GREEN, "short_break": PINK, "long_break": RED
        }[self.current_mode])
        self.canvas.itemconfig("bg_circle", outline={
            "work": GREEN, "short_break": PINK, "long_break": RED
        }[self.current_mode])
        self.canvas.itemconfig("progress", outline={
            "work": RED, "short_break": RED, "long_break": RED
        }[self.current_mode])

        self.timer_paused = False
        self.pause_btn.config(text="暂停", state="disabled")
        self.start_btn.config(state="normal")
        self.skip_btn.config(state="disabled")
        self._update_display()

    def _update_display(self):
        mins = self.remaining_seconds // 60
        secs = self.remaining_seconds % 60
        self.canvas.itemconfig("time", text="{:02d}:{:02d}".format(mins, secs))

        total = {
            "work": WORK_MIN * 60,
            "short_break": SHORT_BREAK_MIN * 60,
            "long_break": LONG_BREAK_MIN * 60,
        }[self.current_mode]
        extent = (1 - self.remaining_seconds / total) * 360
        self.canvas.itemconfig("progress", extent=extent)

    def _update_marks(self):
        full_cycles = self.session_count // CYCLES_BEFORE_LONG_BREAK
        remainder = self.session_count % CYCLES_BEFORE_LONG_BREAK
        self.marks_label.config(text="已完成: {} 个番茄".format(self.session_count))

    def _play_sound(self):
        def _beep():
            for _ in range(3):
                winsound.Beep(880, 200)
                time.sleep(0.15)
                winsound.Beep(1100, 400)
                time.sleep(0.15)
        threading.Thread(target=_beep, daemon=True).start()

    def run(self):
        self.window.update_idletasks()
        w = self.window.winfo_reqwidth()
        h = self.window.winfo_reqheight()
        x = (self.window.winfo_screenwidth() - w) // 2
        y = (self.window.winfo_screenheight() - h) // 2
        self.window.geometry("+{}+{}".format(x, y))
        self.window.mainloop()


if __name__ == "__main__":
    PomodoroTimer().run()

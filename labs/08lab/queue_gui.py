import os
import subprocess
import sys
import tkinter as tk

MAX = 5           # max queue size
STEP_DELAY = 500  # animation speed

# window size settings
BOX_W, BOX_H = 60, 50
GAP = 10
# index numbers go above this
START_X, TOP_Y = 30, 50

NAVY = "#1F3864"  # highlight color
GREY = "#D9D9D9"  # boxes with values


def start_server():
    """start cpp program and connect inputs"""
    here = os.path.dirname(os.path.abspath(__file__))
    if os.name == "nt":
        exe = "queue_server.exe"
    else:
        exe = "queue_server"
    path = os.path.join(here, exe)
    if not os.path.exists(path):
        sys.exit(f"Cannot find {exe}. Build queue_server.cpp "
                 "and put it next to this file.")
    return subprocess.Popen([path], stdin=subprocess.PIPE,
                            stdout=subprocess.PIPE,
                            text=True)


class QueueApp:
    def __init__(self, root):
        self.root = root
        root.title("Circular Queue Animation")
        root.configure(padx=10, pady=10)
        self.server = start_server()
        self.busy = False  # true when animating

        # row 0 text and buttons
        self.entry = tk.Entry(root, width=10,
                              justify="center",
                              font=("Arial", 12))
        self.btn_enq = tk.Button(root, text="Enqueue",
                                 width=12,
                                 command=self.on_enqueue)
        self.btn_deq = tk.Button(root, text="Dequeue",
                                 width=12,
                                 command=self.on_dequeue)
        self.entry.grid(row=0, column=0, padx=5, pady=5)
        self.btn_enq.grid(row=0, column=1, padx=5, pady=5)
        self.btn_deq.grid(row=0, column=2, padx=5, pady=5)

        # row 1 drawing area
        width = START_X + MAX * (BOX_W + GAP) + 110
        self.canvas = tk.Canvas(root, width=width,
                                height=240, bg="white",
                                highlightthickness=0)
        self.canvas.grid(row=1, column=0, columnspan=3,
                         pady=5)

        # row 2 explains step
        self.status = tk.Label(
            root, font=("Arial", 12),
            text="Type a number, then use the buttons.")
        self.status.grid(row=2, column=0, columnspan=3,
                         pady=(5, 0))
        # row 3 errors
        self.message = tk.Label(root, text="", fg="red",
                                font=("Arial", 12, "bold"))
        self.message.grid(row=3, column=0, columnspan=3,
                          pady=(0, 5))

        # enter hits enqueue button
        root.bind("<Return>", lambda event: self.on_enqueue())
        root.protocol("WM_DELETE_WINDOW", self.on_close)

        # ask cpp for start state
        self.state = self.send("S")[1]
        self.draw(self.state)

    # talk to cpp
    def send(self, command):
        """send command and return state"""
        self.server.stdin.write(command + "\n")
        self.server.stdin.flush()  # push to pipe
        reply = self.server.stdout.readline().strip()
        msg, front, rear, count, slots = reply.split("|")
        state = {
            "front": int(front),
            "rear": int(rear),
            "count": int(count),
            # dash means empty slot
            "slots": slots.split(" "),
        }
        return msg, state

    # drawing stuff
    def draw(self, st, highlight=None):
        """draw from state dict"""
        c = self.canvas
        c.delete("all")  # wipe canvas

        for k in range(MAX):
            x = START_X + k * (BOX_W + GAP)
            cx = x + BOX_W / 2
            value = st["slots"][k]
            filled = value != "-"

            # index above box
            c.create_text(cx, TOP_Y - 18, text=str(k),
                          font=("Arial", 12))

            if k == highlight:
                fill, ink = NAVY, "white"
            elif filled:
                fill, ink = GREY, "black"
            else:
                fill, ink = "white", "black"
            c.create_rectangle(x, TOP_Y, x + BOX_W,
                               TOP_Y + BOX_H, fill=fill,
                               outline="black", width=2)
            if filled:
                c.create_text(cx, TOP_Y + BOX_H / 2,
                              text=value, fill=ink,
                              font=("Arial", 16, "bold"))

        # shift arrows if they overlap
        same = st["front"] == st["rear"]
        self.pointer(st["front"], "front", 30,
                     -12 if same else 0)
        self.pointer(st["rear"], "rear", 62,
                     12 if same else 0)

        # count on the right
        right = START_X + MAX * (BOX_W + GAP) + 5
        c.create_text(right, TOP_Y + BOX_H / 2, anchor="w",
                      text=f"count = {st['count']}",
                      font=("Arial", 12))
        c.create_text(START_X, 215, anchor="w",
                      fill="#555555", font=("Arial", 11),
                      text=f"front = {st['front']}    "
                           f"rear = {st['rear']}")

    def pointer(self, index, label, length, shift):
        """draw arrow under box"""
        if not 0 <= index < MAX:
            return
        x = START_X + index * (BOX_W + GAP) + BOX_W / 2 + shift
        y_box = TOP_Y + BOX_H + 4
        self.canvas.create_line(x, y_box + length, x, y_box,
                                arrow=tk.LAST, width=1.5)
        self.canvas.create_text(x, y_box + length + 10,
                                text=label, fill=NAVY,
                                font=("Arial", 11))

    # button events
    def on_enqueue(self):
        if self.busy:
            return
        try:
            value = int(self.entry.get().strip())
        except ValueError:
            self.message.config(
                text="Please type a whole number first.")
            return
        self.message.config(text="")

        old = self.state  # save old state
        reply, new = self.send(f"E {value}")
        if reply.startswith("Queue is full"):
            self.message.config(text="Queue is full!")
            self.status.config(
                text=f"Nothing changes: count == MAX ({MAX})")
            return

        r_old, r_new = old["rear"], new["rear"]
        c_old, c_new = old["count"], new["count"]
        frames = [
            # step 1 math for rear
            (old, r_new,
             f"Step 1: rear = ({r_old} + 1) % {MAX} "
             f"= {r_new}"),
            # step 2 add value
            (self.mix(old, slots=new["slots"], rear=r_new),
             r_new, f"Step 2: arr[{r_new}] = {value}"),
            # step 3 update count
            (new, None,
             f"Step 3: count = {c_old} + 1 = {c_new}"),
        ]
        self.play(frames, new)

    def on_dequeue(self):
        if self.busy:
            return
        self.message.config(text="")

        old = self.state
        reply, new = self.send("D")
        if reply.startswith("Queue is empty"):
            self.message.config(text="Queue is empty!")
            self.status.config(
                text="Nothing to remove: count == 0")
            return

        f_old, f_new = old["front"], new["front"]
        c_old, c_new = old["count"], new["count"]
        leaving = old["slots"][f_old]  # value that leaves
        blank = list(old["slots"])
        blank[f_old] = "-"  # clear front slot
        frames = [
            # step 1 front leaves
            (old, f_old,
             f"Step 1: arr[{f_old}] = {leaving} leaves"),
            # step 2 move front
            (self.mix(old, slots=blank, front=f_new), f_old,
             f"Step 2: front = ({f_old} + 1) % {MAX} "
             f"= {f_new}"),
            # step 3 lower count
            (new, None,
             f"Step 3: count = {c_old} - 1 = {c_new}"),
        ]
        self.play(frames, new)

    # animation code
    @staticmethod
    def mix(state, **changes):
        """helper to change state copy"""
        copy = dict(state)
        copy.update(changes)
        return copy

    def set_busy(self, busy):
        self.busy = busy
        look = "disabled" if busy else "normal"
        self.btn_enq.config(state=look)
        self.btn_deq.config(state=look)

    def play(self, frames, final_state, i=0):
        """run animation step"""
        if i == 0:
            self.set_busy(True)
        picture, highlight, text = frames[i]
        self.draw(picture, highlight)
        self.status.config(text=text)

        if i + 1 < len(frames):
            self.root.after(STEP_DELAY, self.play, frames,
                            final_state, i + 1)
        else:
            self.state = final_state
            # wait and reset
            self.root.after(STEP_DELAY, self.set_busy, False)

    # close window
    def on_close(self):
        try:
            # tell cpp to quit
            self.server.stdin.write("Q\n")
            self.server.stdin.flush()
        except OSError:
            pass
        self.server.terminate()
        self.root.destroy()


def main():
    root = tk.Tk()
    QueueApp(root)
    root.mainloop()


if __name__ == "__main__":
    main()
# TECH VEDA Debug Stories: code samples

Code for the "Try it yourself" sections of the Debug Stories published on
[techveda.live](https://www.techveda.live). Each directory belongs to one
article and is named after the article's address (slug).

The code is printed in full in each article. This repository exists so that
you can clone it and run the samples without copying from the page.

## Samples

| Directory | Article | What it shows | Runs in |
|---|---|---|---|
| [buffer-overflow-in-memcpy-raspberry-pi-4](buffer-overflow-in-memcpy-raspberry-pi-4/) | [Buffer Overflow in memcpy on a Raspberry Pi 4: Which Size Did the Kernel Check Against?](https://www.techveda.live/2026/12/15/buffer-overflow-in-memcpy-raspberry-pi-4/) | The size a compiler reports for a `counted_by` flexible array before and after the counter is set | User space |

## How to use

```
git clone https://github.com/techveda-live/debug-story-samples.git
cd debug-story-samples/<directory>
make run
```

Each directory has its own README with the prerequisites, the commands, the
output we recorded and the compiler versions used.

## Safety

Samples that run in user space are safe on any machine. A sample that loads a
kernel module or provokes a kernel failure says so at the top of its README.
Run those only in a disposable virtual machine, never on a production system.

## Licence

GPL-2.0-only. Every source file carries an SPDX identifier.

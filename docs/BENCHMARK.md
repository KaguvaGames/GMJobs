# Benchmark: when is a job worth it?

Made by page 6 of the demo (`scr_jb_bench`), in the VM. YYC was not measured: its loops are faster, so its crossovers lie higher.
Each cell has three medians in milliseconds:

1. **GML**: how long the game stands still for the GML loop or the built-in function.
2. **blocks**: how long the game stands still for a job: copying the data in, starting, and copying the result out.
3. **ready**: from the start until the result is copied out, for a game that only waits (`jobs_wait`).

The first crossover is the size from which a job keeps the frame shorter (blocks < GML); the second, from which it is faster even if the
game waits for it at once (ready < GML). Both lie between two measured sizes. All machines had other work to do at the same time, so trust the
sizes to a factor of two or three, not the digits. The Mac and Windows tables are the calmer of two runs; in the other Mac run some times were much
higher, from other work on the machine.


## macOS, Mac mini M1

| Work | Frame shorter from | Faster from |
|---|---|---|
| sort numbers (array_sort) | about 200 numbers | about 400 |
| move records (a loop) | about 30 records | about 40 |
| sum, smallest, largest (a loop) | about 20 numbers | about 40 |
| keep some (a loop) | about 50 numbers | about 80 |
| distances on a grid (a loop) | under 100 cells | under 100 |
| invert an image (a loop) | about 20 pixels | about 30 |
| compress (buffer_compress) | about 100 bytes | over 8000000 |
| SHA-1 (buffer_sha1) | about 600 bytes | about 7000 |
| JSON (json_parse) | about 100 bytes | about 100 |

sort numbers (array_sort)

| Size | GML | blocks | ready |
|---|---|---|---|
| 30 | 0.002 | 0.007 | 0.015 |
| 100 | 0.004 | 0.007 | 0.019 |
| 300 | 0.018 | 0.008 | 0.024 |
| 1,000 | 0.097 | 0.009 | 0.021 |
| 3,000 | 0.357 | 0.013 | 0.040 |
| 10,000 | 1.38 | 0.019 | 0.092 |
| 100,000 | 17.94 | 0.089 | 1.17 |
| 1,000,000 | 228 | 0.618 | 7.46 |

move records (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.004 | 0.011 | 0.016 |
| 30 | 0.012 | 0.010 | 0.015 |
| 100 | 0.039 | 0.010 | 0.016 |
| 300 | 0.116 | 0.011 | 0.016 |
| 1,000 | 0.391 | 0.015 | 0.025 |
| 10,000 | 3.87 | 0.036 | 0.093 |
| 100,000 | 78.57 | 0.748 | 1.15 |

sum, smallest, largest (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.007 | 0.010 | 0.018 |
| 30 | 0.009 | 0.008 | 0.016 |
| 100 | 0.027 | 0.006 | 0.009 |
| 300 | 0.080 | 0.005 | 0.011 |
| 1,000 | 0.340 | 0.008 | 0.015 |
| 10,000 | 4.29 | 0.036 | 0.140 |
| 100,000 | 25.64 | 0.062 | 0.312 |
| 1,000,000 | 260 | 0.402 | 3.15 |

keep some (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.004 | 0.013 | 0.019 |
| 30 | 0.009 | 0.015 | 0.023 |
| 100 | 0.038 | 0.020 | 0.032 |
| 300 | 0.066 | 0.010 | 0.032 |
| 1,000 | 0.189 | 0.009 | 0.034 |
| 10,000 | 1.86 | 0.014 | 0.101 |
| 100,000 | 19.30 | 0.147 | 0.488 |
| 1,000,000 | 232 | 0.888 | 2.77 |

distances on a grid (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.095 | 0.011 | 0.015 |
| 400 | 0.317 | 0.008 | 0.015 |
| 1,600 | 1.32 | 0.017 | 0.062 |
| 10,000 | 8.23 | 0.049 | 0.425 |
| 40,000 | 33.01 | 0.073 | 1.61 |
| 250,000 | 423 | 0.556 | 22.32 |

invert an image (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 16 | 0.011 | 0.014 | 0.019 |
| 64 | 0.026 | 0.007 | 0.010 |
| 256 | 0.157 | 0.012 | 0.015 |
| 1,024 | 0.777 | 0.022 | 0.033 |
| 16,384 | 9.40 | 0.056 | 0.097 |
| 262,144 | 287 | 0.937 | 1.52 |

compress (buffer_compress)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.005 | 0.006 | 0.011 |
| 1,000 | 0.021 | 0.009 | 0.032 |
| 10,000 | 0.735 | 0.034 | 0.685 |
| 100,000 | 2.82 | 0.071 | 2.48 |
| 1,000,000 | 8.32 | 0.319 | 8.61 |
| 8,000,000 | 31.15 | 0.583 | 44.48 |

SHA-1 (buffer_sha1)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.002 | 0.005 | 0.006 |
| 1,000 | 0.006 | 0.004 | 0.010 |
| 10,000 | 0.058 | 0.004 | 0.053 |
| 100,000 | 0.571 | 0.010 | 0.478 |
| 1,000,000 | 6.08 | 0.078 | 5.20 |
| 8,000,000 | 47.98 | 0.401 | 42.44 |

JSON (json_parse)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.019 | 0.021 | 0.029 |
| 1,000 | 0.111 | 0.011 | 0.015 |
| 10,000 | 0.749 | 0.015 | 0.065 |
| 100,000 | 7.49 | 0.075 | 0.618 |
| 1,000,000 | 87.76 | 0.757 | 7.19 |

## Windows, i7-7700HQ

| Work | Frame shorter from | Faster from |
|---|---|---|
| sort numbers (array_sort) | about 200 numbers | about 200 |
| move records (a loop) | about 40 records | about 70 |
| sum, smallest, largest (a loop) | about 20 numbers | about 30 |
| keep some (a loop) | about 40 numbers | about 60 |
| distances on a grid (a loop) | under 100 cells | under 100 |
| invert an image (a loop) | about 20 pixels | about 30 |
| compress (buffer_compress) | about 500 bytes | about 30000 |
| SHA-1 (buffer_sha1) | about 3000 bytes | about 20000 |
| JSON (json_parse) | about 100 bytes | about 200 |

sort numbers (array_sort)

| Size | GML | blocks | ready |
|---|---|---|---|
| 30 | 0.011 | 0.041 | 0.075 |
| 100 | 0.029 | 0.045 | 0.072 |
| 300 | 0.103 | 0.048 | 0.075 |
| 1,000 | 0.482 | 0.063 | 0.116 |
| 3,000 | 0.976 | 0.084 | 0.169 |
| 10,000 | 5.50 | 0.122 | 0.413 |
| 100,000 | 70.09 | 0.575 | 2.73 |
| 1,000,000 | 810 | 9.55 | 28.86 |

move records (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.016 | 0.050 | 0.072 |
| 30 | 0.051 | 0.074 | 0.105 |
| 100 | 0.222 | 0.093 | 0.149 |
| 300 | 0.532 | 0.103 | 0.165 |
| 1,000 | 2.05 | 0.144 | 0.217 |
| 10,000 | 26.04 | 0.219 | 0.380 |
| 100,000 | 249 | 2.11 | 3.24 |

sum, smallest, largest (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.017 | 0.025 | 0.037 |
| 30 | 0.044 | 0.027 | 0.041 |
| 100 | 0.139 | 0.032 | 0.050 |
| 300 | 0.443 | 0.043 | 0.065 |
| 1,000 | 1.38 | 0.075 | 0.110 |
| 10,000 | 15.76 | 0.083 | 0.214 |
| 100,000 | 564 | 1.37 | 4.36 |
| 1,000,000 | 5714 | 4.81 | 16.75 |

keep some (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.052 | 0.143 | 0.201 |
| 30 | 0.091 | 0.120 | 0.198 |
| 100 | 0.391 | 0.155 | 0.227 |
| 300 | 1.24 | 0.189 | 0.309 |
| 1,000 | 4.70 | 0.215 | 0.404 |
| 10,000 | 44.40 | 0.263 | 1.57 |
| 100,000 | 118 | 0.206 | 2.90 |
| 1,000,000 | 1074 | 3.06 | 11.30 |

distances on a grid (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.384 | 0.049 | 0.066 |
| 400 | 2.12 | 0.096 | 0.156 |
| 1,600 | 8.39 | 0.100 | 0.279 |
| 10,000 | 46.19 | 0.109 | 1.20 |
| 40,000 | 227 | 0.232 | 4.77 |
| 250,000 | 1952 | 3.22 | 118 |

invert an image (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 16 | 0.082 | 0.104 | 0.135 |
| 64 | 0.599 | 0.171 | 0.218 |
| 256 | 1.75 | 0.196 | 0.246 |
| 1,024 | 9.33 | 0.239 | 0.298 |
| 16,384 | 146 | 0.264 | 0.947 |
| 262,144 | 2199 | 5.58 | 8.68 |

compress (buffer_compress)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.073 | 0.145 | 0.252 |
| 1,000 | 0.239 | 0.181 | 0.456 |
| 10,000 | 3.03 | 0.208 | 3.30 |
| 100,000 | 13.94 | 0.296 | 12.43 |
| 1,000,000 | 74.47 | 3.28 | 32.91 |
| 8,000,000 | 492 | 11.56 | 142 |

SHA-1 (buffer_sha1)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.017 | 0.095 | 0.129 |
| 1,000 | 0.044 | 0.100 | 0.151 |
| 10,000 | 0.302 | 0.114 | 0.335 |
| 100,000 | 3.13 | 0.189 | 2.30 |
| 1,000,000 | 36.20 | 0.621 | 24.57 |
| 8,000,000 | 281 | 10.02 | 215 |

JSON (json_parse)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.078 | 0.087 | 0.115 |
| 1,000 | 0.822 | 0.146 | 0.256 |
| 10,000 | 9.77 | 0.186 | 0.935 |
| 100,000 | 96.31 | 0.498 | 6.69 |
| 1,000,000 | 936 | 1.94 | 86.17 |

## HTML5, headless Edge on a laptop with 12 threads, 4 Web Workers

| Work | Frame shorter from | Faster from |
|---|---|---|
| sort numbers (array_sort) | about 100 numbers | about 200 |
| move records (a loop) | about 200 records | about 300 |
| sum, smallest, largest (a loop) | about 300 numbers | about 900 |
| keep some (a loop) | about 300 numbers | about 1000 |
| distances on a grid (a loop) | about 100 cells | about 300 |
| invert an image (a loop) | about 70 pixels | about 200 |
| compress (buffer_compress) | under 100 bytes | under 100 |
| SHA-1 (buffer_sha1) | under 100 bytes | under 100 |
| JSON (json_parse) | about 100 bytes | about 100 |

sort numbers (array_sort)

| Size | GML | blocks | ready |
|---|---|---|---|
| 30 | 0.033 | 0.033 | 0.133 |
| 100 | 0.060 | 0.060 | 0.120 |
| 300 | 0.200 | 0.067 | 0.133 |
| 1,000 | 1.90 | 0.300 | 0.400 |
| 3,000 | 5.90 | 0.300 | 0.600 |
| 10,000 | 29.10 | 0.700 | 2.30 |
| 100,000 | 390 | 1.60 | 12.30 |

move records (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.000 | 0.100 | 0.200 |
| 30 | 0.040 | 0.120 | 0.240 |
| 100 | 0.080 | 0.140 | 0.200 |
| 300 | 0.225 | 0.150 | 0.200 |
| 1,000 | 1.10 | 0.400 | 0.600 |
| 10,000 | 11.50 | 0.700 | 1.20 |
| 100,000 | 86.90 | 5.20 | 8.00 |

sum, smallest, largest (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.000 | 0.000 | 0.100 |
| 30 | 0.045 | 0.051 | 0.187 |
| 100 | 0.036 | 0.069 | 0.221 |
| 300 | 0.000 | 0.000 | 0.100 |
| 1,000 | 0.233 | 0.033 | 0.100 |
| 10,000 | 2.20 | 0.200 | 0.400 |
| 100,000 | 38.70 | 0.700 | 4.10 |

keep some (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.000 | 0.050 | 0.100 |
| 30 | 0.000 | 0.033 | 0.100 |
| 100 | 0.018 | 0.045 | 0.097 |
| 300 | 0.050 | 0.050 | 0.100 |
| 1,000 | 0.200 | 0.100 | 0.200 |
| 10,000 | 3.20 | 0.300 | 0.800 |
| 100,000 | 33.10 | 1.00 | 5.90 |

distances on a grid (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.000 | 0.000 | 0.100 |
| 400 | 1.20 | 0.200 | 0.300 |
| 1,600 | 2.20 | 0.200 | 0.500 |
| 10,000 | 14.60 | 0.400 | 2.40 |
| 40,000 | 77.30 | 0.600 | 9.10 |
| 250,000 | 355 | 2.50 | 65.10 |

invert an image (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 16 | 0.033 | 0.033 | 0.067 |
| 64 | 0.037 | 0.039 | 0.070 |
| 256 | 0.200 | 0.100 | 0.150 |
| 1,024 | 0.800 | 0.300 | 0.400 |
| 16,384 | 9.40 | 0.500 | 0.700 |
| 262,144 | 169 | 3.00 | 5.40 |

compress (buffer_compress)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 1.20 | 0.300 | 0.400 |
| 1,000 | 1.40 | 0.100 | 0.400 |
| 10,000 | 16.40 | 0.500 | 5.50 |
| 100,000 | 63.80 | 0.600 | 12.40 |

SHA-1 (buffer_sha1)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.200 | 0.100 | 0.100 |
| 1,000 | 0.200 | 0.000 | 0.100 |
| 10,000 | 2.70 | 0.200 | 0.500 |
| 100,000 | 38.60 | 0.300 | 3.40 |

JSON (json_parse)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.050 | 0.050 | 0.050 |
| 1,000 | 0.300 | 0.100 | 0.100 |
| 10,000 | 6.40 | 0.300 | 0.600 |
| 100,000 | 43.90 | 0.900 | 2.70 |

## Linux, Ubuntu 24.04 in a busy virtual machine, 3 threads

| Work | Frame shorter from | Faster from |
|---|---|---|
| sort numbers (array_sort) | about 200 numbers | about 300 |
| move records (a loop) | about 60 records | about 80 |
| sum, smallest, largest (a loop) | about 50 numbers | about 60 |
| keep some (a loop) | about 200 numbers | about 200 |
| distances on a grid (a loop) | under 100 cells | under 100 |
| invert an image (a loop) | about 50 pixels | about 80 |
| compress (buffer_compress) | about 2000 bytes | over 8000000 |
| SHA-1 (buffer_sha1) | about 8000 bytes | about 3000000 |
| JSON (json_parse) | about 200 bytes | about 300 |

sort numbers (array_sort)

| Size | GML | blocks | ready |
|---|---|---|---|
| 30 | 0.321 | 3.21 | 3.77 |
| 100 | 0.507 | 2.25 | 5.32 |
| 300 | 4.56 | 1.07 | 3.29 |
| 1,000 | 30.75 | 8.51 | 21.35 |
| 3,000 | 84.23 | 12.22 | 12.68 |
| 10,000 | 148 | 0.565 | 7.36 |
| 100,000 | 1328 | 1.98 | 23.75 |

move records (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.202 | 0.932 | 1.19 |
| 30 | 0.467 | 1.04 | 1.57 |
| 100 | 1.42 | 0.825 | 1.00 |
| 300 | 14.68 | 1.01 | 2.92 |
| 1,000 | 28.86 | 1.03 | 1.61 |
| 10,000 | 224 | 1.33 | 2.51 |
| 100,000 | 2013 | 3.65 | 42.26 |

sum, smallest, largest (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.115 | 0.312 | 0.574 |
| 30 | 0.295 | 0.531 | 0.661 |
| 100 | 0.945 | 0.302 | 0.466 |
| 300 | 4.06 | 0.717 | 0.724 |
| 1,000 | 12.96 | 0.605 | 0.953 |
| 10,000 | 113 | 0.383 | 1.23 |
| 100,000 | 1152 | 0.890 | 8.44 |

keep some (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 10 | 0.089 | 0.459 | 0.537 |
| 30 | 0.212 | 1.47 | 1.49 |
| 100 | 0.701 | 1.26 | 1.27 |
| 300 | 2.25 | 1.39 | 1.41 |
| 1,000 | 10.38 | 1.27 | 1.77 |
| 10,000 | 74.44 | 3.95 | 5.06 |
| 100,000 | 991 | 1.46 | 65.17 |

distances on a grid (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 4.84 | 0.899 | 1.14 |
| 400 | 13.80 | 0.698 | 0.890 |
| 1,600 | 82.87 | 1.21 | 2.36 |
| 10,000 | 2.06 | 0.673 | 1.04 |
| 40,000 | 2303 | 2.75 | 53.49 |

invert an image (a loop)

| Size | GML | blocks | ready |
|---|---|---|---|
| 16 | 0.262 | 0.944 | 0.953 |
| 64 | 1.04 | 0.716 | 1.63 |
| 256 | 10.25 | 0.442 | 0.622 |
| 1,024 | 44.06 | 1.72 | 1.91 |
| 16,384 | 603 | 0.832 | 2.81 |

compress (buffer_compress)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.157 | 1.29 | 2.56 |
| 1,000 | 0.289 | 0.443 | 3.44 |
| 10,000 | 6.16 | 1.27 | 8.57 |
| 100,000 | 13.07 | 0.429 | 14.87 |
| 1,000,000 | 87.81 | 1.21 | 121 |
| 8,000,000 | 974 | 91.91 | 1040 |

SHA-1 (buffer_sha1)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.027 | 0.144 | 0.181 |
| 1,000 | 0.070 | 0.330 | 0.454 |
| 10,000 | 0.527 | 0.459 | 0.826 |
| 100,000 | 4.87 | 2.80 | 4.63 |
| 1,000,000 | 50.80 | 4.37 | 68.44 |
| 8,000,000 | 442 | 7.15 | 343 |

JSON (json_parse)

| Size | GML | blocks | ready |
|---|---|---|---|
| 100 | 0.224 | 0.337 | 0.550 |
| 1,000 | 1.57 | 0.373 | 0.602 |
| 10,000 | 21.65 | 0.530 | 1.67 |
| 100,000 | 293 | 3.29 | 17.22 |
| 1,000,000 | 2045 | 6.35 | 132 |

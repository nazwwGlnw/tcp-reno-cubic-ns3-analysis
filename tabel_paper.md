| Kondisi                    | Varian              | Throughput (Mbps)   | Waktu transfer (s)   | Byte diterima   | Retransmisi   | Selesai   |
|:---------------------------|:--------------------|:--------------------|:---------------------|:----------------|:--------------|:----------|
| C1: delay 0 ms, loss 0%    | CUBIC (TcpCubic)    | 9.637 ± 0.000       | 4.151 ± 0.000        | 5.000.000       | 4.0 ± 0.0     | 3/3       |
| C1: delay 0 ms, loss 0%    | Reno (TcpLinuxReno) | 9.634 ± 0.000       | 4.152 ± 0.000        | 5.000.000       | 21.0 ± 0.0    | 3/3       |
| C2: delay 20 ms, loss 0%   | CUBIC (TcpCubic)    | 8.554 ± 0.000       | 4.676 ± 0.000        | 5.000.000       | 4.0 ± 0.0     | 3/3       |
| C2: delay 20 ms, loss 0%   | Reno (TcpLinuxReno) | 9.388 ± 0.000       | 4.261 ± 0.000        | 5.000.000       | 28.0 ± 0.0    | 3/3       |
| C3: delay 50 ms, loss 0%   | CUBIC (TcpCubic)    | 7.783 ± 0.000       | 5.139 ± 0.000        | 5.000.000       | 73.0 ± 0.0    | 3/3       |
| C3: delay 50 ms, loss 0%   | Reno (TcpLinuxReno) | 7.939 ± 0.000       | 5.038 ± 0.000        | 5.000.000       | 41.0 ± 0.0    | 3/3       |
| C4: delay 0 ms, loss 0,5%  | CUBIC (TcpCubic)    | 9.593 ± 0.015       | 4.170 ± 0.007        | 5.000.000       | 17.0 ± 5.6    | 3/3       |
| C4: delay 0 ms, loss 0,5%  | Reno (TcpLinuxReno) | 9.448 ± 0.266       | 4.236 ± 0.121        | 5.000.000       | 16.7 ± 5.0    | 3/3       |
| C5: delay 0 ms, loss 1%    | CUBIC (TcpCubic)    | 8.477 ± 1.275       | 4.796 ± 0.768        | 5.000.000       | 34.3 ± 3.2    | 3/3       |
| C5: delay 0 ms, loss 1%    | Reno (TcpLinuxReno) | 8.786 ± 0.964       | 4.591 ± 0.531        | 5.000.000       | 34.7 ± 3.1    | 3/3       |
| C6: delay 20 ms, loss 0,5% | CUBIC (TcpCubic)    | 6.200 ± 2.264       | 6.963 ± 2.102        | 5.000.000       | 16.7 ± 5.0    | 3/3       |
| C6: delay 20 ms, loss 0,5% | Reno (TcpLinuxReno) | 6.137 ± 1.531       | 6.766 ± 1.495        | 5.000.000       | 16.7 ± 5.0    | 3/3       |
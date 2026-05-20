# Section: Cdl Tdl

> Extracted from 3GPP TR 38.901 — pages: [5, 9, 10, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 82, 94]

---

## Page 5

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
4
3GPP TR 38.901 version 14.3.0 Release 14
7.6.8 
Explicit ground reflection model ................................................................................................................ 63 
7.7 
Channel models for link-level evaluations ....................................................................................................... 66 
7.7.1 
Clustered Delay Line (CDL) models .......................................................................................................... 66 
7.7.2 
Tapped Delay Line (TDL) models .............................................................................................................. 70 
7.7.3 
Scaling of delays ......................................................................................................................................... 73 
7.7.4 
Spatial filter for generating TDL channel model ........................................................................................ 74 
7.7.4.1 
Exemplary filters/antenna patterns ........................................................................................................ 74 
7.7.4.2 
Generation procedure ............................................................................................................................ 75 
7.7.5 
Extension for MIMO simulations ............................................................................................................... 75 
7.7.5.1 
CDL extension: Scaling of angles ......................................................................................................... 75 
7.7.5.2 
TDL extension: Applying a correlation matrix ..................................................................................... 76 
7.7.6 
K-factor for LOS channel models ............................................................................................................... 76 
7.8 
Channel model calibration ................................................................................................................................ 77 
7.8.1 
Large scale calibration ................................................................................................................................ 77 
7.8.2 
Full calibration ............................................................................................................................................ 78 
7.8.3 
Calibration of additional features ................................................................................................................ 78 
8 
Map-based hybrid channel model (Alternative channel model methodology) ...................................... 81 
8.1 
Coordinate system ............................................................................................................................................ 81 
8.2 
Scenarios .......................................................................................................................................................... 81 
8.3 
Antenna modelling ........................................................................................................................................... 81 
8.4 
Channel generation ........................................................................................................................................... 81 
Annex A:  
Further parameter definitions ............................................................................................. 92 
A.1 
Calculation of angular spread ........................................................................................................................... 92 
A.2 
Calculation of mean angle ................................................................................................................................ 92 
Annex B:  
Change history ...................................................................................................................... 93 
History .............................................................................................................................................................. 94 
 


---

## Page 9

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
8
3GPP TR 38.901 version 14.3.0 Release 14
μlgASD 
mean value of 10-base logarithm of azimuth angle spread of departure 
μlgDS 
mean value of 10-base logarithm of delay spread 
μlgZSA 
mean value of 10-base logarithm of zenith angle spread of arrival 
μlgZSD 
mean value of 10-base logarithm of zenith angle spread of departure 
LOS
Pr
 
LOS probability 
V
SLA  
side-lobe attenuation in vertical direction 
σlgASA 
standard deviation of 10-base logarithm of azimuth angle spread of arrival 
σlgASD 
standard deviation of 10-base logarithm of azimuth angle spread of departure 
σlgDS 
standard deviation value of 10-base logarithm of delay spread 
σlgZSA 
standard deviation of 10-base logarithm of zenith angle spread of arrival 
σlgZSD 
standard deviation of 10-base logarithm of zenith angle spread of departure 
 
standard deviation of SF 
 
azimuth angle 
 
zenith angle 
 
spherical basis vector (unit vector) for GCS 
 
spherical basis vector (unit vector) for LCS 
 
horizontal 3 dB beamwidth of an antenna 
 
spherical basis vector (unit vector), orthogonal to 
, for GCS 
 
spherical basis vector (unit vector), orthogonal to 
, for LCS 
etilt
θ
 
electrical steering angle in vertical direction 
 
vertical 3 dB beamwidth of an antenna 
ψ 
Angular displacement between two pairs of unit vectors 
 
3.3 
Abbreviations 
For the purposes of the present document, the abbreviations given in TR 21.905 [1] and the following apply. An 
abbreviation defined in the present document takes precedence over the definition of the same abbreviation, if any, in 
TR 21.905 [1]. 
2D 
two-dimensional 
3D 
three-dimensional 
AOA 
Azimuth angle Of Arrival 
AOD 
Azimuth angle Of Departure 
AS 
Angular Spread 
ASA 
Azimuth angle Spread of Arrival 
ASD 
Azimuth angle Spread of Departure 
BF 
Beamforming 
BS 
Base Station 
BP 
Breakpoint 
BW 
Beamwidth 
CDF 
Cumulative Distribution Function 
CDL 
Clustered Delay Line 
CRS 
Common Reference Signal 
D2D 
Device-to-Device 
DFT 
Discrete Fourier Transform 
DS 
Delay Spread 
GCS 
Global Coordinate System 
IID 
Independent and identically distributed 
InH 
Indoor Hotspot 
IRR 
Infrared Reflecting 
ISD 
Intersite Distance 
K 
Ricean K factor 
LCS 
Local Coordinate System 
SF
σ
φ
θ
φˆ
φ′ˆ
3dB
φ
θˆ
φˆ
θ ′ˆ
φ′ˆ
3dB
θ


---

## Page 10

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
9
3GPP TR 38.901 version 14.3.0 Release 14
LOS 
Line Of Sight 
MIMO 
Multiple-Input-Multiple-Output 
MPC 
Multipath Component 
NLOS 
Non-LOS 
O2I 
Outdoor-to-Indoor 
O2O 
Outdoor-to-Outdoor 
OFDM 
Orthogonal Frequency-Division Multiplexing 
PAS 
Power angular spectrum 
PL 
Path Loss 
PRB 
Physical Resource Block 
RCS 
Radar cross-section 
RMa 
Rural Macro 
RMS 
Root Mean Square 
RSRP 
Reference Signal Received Power 
Rx 
Receiver 
SCM 
Spatial Channel Model 
SINR 
Signal-to-Interference-plus-Noise Ratio 
SIR 
Signal-to-Interference Ratio 
SSCM 
Statistical Spatial Channel Model 
SF 
Shadow Fading 
SLA 
Sidelobe Attenuation 
TDL 
Tapped Delay Line 
TOA 
Time Of Arrival 
TRP 
Transmission Reception Point 
Tx 
Transmitter 
UMa 
Urban Macro 
UMi 
Urban Micro 
UT 
User Terminal 
UTD 
Uniform Theory of Diffraction 
V2V 
Vehicle-to-Vehicle 
XPR 
Cross-Polarization Ratio 
ZOA 
Zenith angle Of Arrival 
ZOD 
Zenith angle Of Departure 
ZSA 
Zenith angle Spread of Arrival 
ZSD 
Zenith angle Spread of Departure 
 
4 
Introduction 
At 3GPP TSG RAN #69 meeting the Study Item Description on "Study on channel model for frequency spectrum above 
6 GHz" was approved [2]. This study item covers the identification of the status/expectation of existing information on 
high frequencies (e.g. spectrum allocation, scenarios of interest, measurements, etc), and the channel model(s) for 
frequencies up to 100 GHz. This technical report documents the channel model(s). The new channel model has to a 
large degree been aligned with earlier channel models for <6 GHz such as the 3D SCM model (3GPP TR 36.873) or 
IMT-Advanced (ITU-R M.2135). The new model supports comparisons across frequency bands over the range 0.5-100 
GHz. The modelling methods defined in this technical report are generally applicable over the range 0.5-100 GHz, 
unless explicitly mentioned otherwise in this technical report for specific modelling method, involved parameters and/or 
scenario. 
The channel model is applicable for link and system level simulations in the following conditions: 
- 
For system level simulations, supported scenarios are urban microcell street canyon, urban macrocell, indoor 
office, and rural macrocell. 
- 
Bandwidth is supported up to 10% of the center frequency but no larger than 2GHz. 
- 
Mobility of one end of the link is supported 
- 
For the stochastic model, spatial consistency is supported by correlation of LSPs and SSPs as well as 
LOS/NLOS state. 


---

## Page 67

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
66
3GPP TR 38.901 version 14.3.0 Release 14
 
Figure 7.6.8-1: Relative permittivity and conductivity as a function of frequency [20] 
7.7 
Channel models for link-level evaluations 
7.7.1 
Clustered Delay Line (CDL) models 
The CDL models are defined for the full frequency range from 0.5 GHz to 100 GHz with a maximum bandwidth of 2 
GHz. CDL models can be implemented by e.g., coefficient generation Step 10 and Step 11 in Subclause 7.5 or 
generating TDL model using spatial filter from Subclause 7.7.4. Three CDL models, namely CDL-A, CDL-B and CDL-
C are constructed to represent three different channel profiles for NLOS while CDL-D and CDL-E are constructed for 
LOS, the parameters of which can be found respectively in Table 7.7.1-1, Table 7.7.1-2 , Table 7.7.1-3, Table 7.7.1-4 
and Table 7.7.1-5.  


---

## Page 68

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
67
3GPP TR 38.901 version 14.3.0 Release 14
Each CDL model can be scaled in delay so that the model achieves a desired RMS delay spread, according to the 
procedure described in Subclause 7.7.3. Each CDL model can also be scaled in angles so that the model achieves 
desired angle spreads, according to the procedure described in Subclause 7.7.5.1.  
For LOS channel models, the K-factor of CDL-D and CDL-E can be set to a desired value following the procedure 
described in Subclause 7.7.6. 
For modelling effect of beamforming in a simplified way, a brick-wall window can be applied to a delay-scaled CDL 
model. The power shall be normalized after applying the window. A TDL model for simplified evaluations can be 
obtained from the CDL model, according to this method.  
The following step by step procedure should be used to generate channel coefficients using the CDL models.  
 
Step 1: Generate departure and arrival angles 
Generate arrival angles of azimuth using the following equation 
 
m
n
m
n
c
α
φ
φ
ASA
AOA
,
AOA
,
,
+
=
, 
(7.7-0a) 
Where φn,AOA is the cluster AOA and cASA is the cluster-wise rms azimuth spread of arrival angles (cluster ASA) in 
Tables 7.7.1.1 – 7.7.1.5 below, and αm denotes the ray offset angles within a cluster given by Table 7.5-3. If angular 
scaling according to Subclause 7.7.5.1 is used, this is applied to the ray angles 
AOA
,
,m
n
φ
, The generation of AOD (
AOD
,
,m
n
φ
), ZSA (
ZOA
,
,m
n
θ
), and ZSD (
ZOD
,
,m
n
θ
) follows a procedure similar to AOA as described above. 
 
Step 2: Coupling of rays within a cluster for both azimuth and elevation 
Couple randomly AOD angles 
AOD
,
,m
n
φ
 to AOA angles 
AOA
,
,m
n
φ
 within a cluster n. Couple randomly ZOD angles 
ZOD
,
,m
n
θ
 with ZOA angles 
ZOA
,
,m
n
θ
using the same procedure. Couple randomly AOD angles 
AOD
,
,m
n
φ
 with ZOD 
angles 
ZOD
,
,m
n
θ
within a cluster n. 
 
Step 3: Generate the cross polarization power ratios 
Generate the cross polarization power ratios (XPR) κ for each ray m of each cluster n as 
 
10
/
,
10X
m
n
=
κ
, 
(7.7-0b) 
where X is the per-cluster XPR in dB from Tables 7.7.1.1 – 7.7.1.5.  
 
Step 4: Coefficient generation 
Follow the same procedure as in Steps 10 and 11 in Subclause 7.5, with the exception that all clusters are treated as 
"weaker cluster", i.e. no further sub-clusters in delay should be generated. Additional clusters representing delay spread 
of the stronger clusters are already provided in Tables 7.7.1.1 – 7.7.1.5. 
 


---

## Page 69

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
68
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.7.1-1. CDL-A 
Cluster # 
Normalized delay 
Power in [dB] 
AOD in [°] 
AOA in [°] 
ZOD in [°] 
ZOA in [°] 
1 
0.0000 
-13.4 
-178.1 
51.3 
50.2 
125.4 
2 
0.3819 
0 
-4.2 
-152.7 
93.2 
91.3 
3 
0.4025 
-2.2 
-4.2 
-152.7 
93.2 
91.3 
4 
0.5868 
-4 
-4.2 
-152.7 
93.2 
91.3 
5 
0.4610 
-6 
90.2 
76.6 
122 
94 
6 
0.5375 
-8.2 
90.2 
76.6 
122 
94 
7 
0.6708 
-9.9 
90.2 
76.6 
122 
94 
8 
0.5750 
-10.5 
121.5 
-1.8 
150.2 
47.1 
9 
0.7618 
-7.5 
-81.7 
-41.9 
55.2 
56 
10 
1.5375 
-15.9 
158.4 
94.2 
26.4 
30.1 
11 
1.8978 
-6.6 
-83 
51.9 
126.4 
58.8 
12 
2.2242 
-16.7 
134.8 
-115.9 
171.6 
26 
13 
2.1718 
-12.4 
-153 
26.6 
151.4 
49.2 
14 
2.4942 
-15.2 
-172 
76.6 
157.2 
143.1 
15 
2.5119 
-10.8 
-129.9 
-7 
47.2 
117.4 
16 
3.0582 
-11.3 
-136 
-23 
40.4 
122.7 
17 
4.0810 
-12.7 
165.4 
-47.2 
43.3 
123.2 
18 
4.4579 
-16.2 
148.4 
110.4 
161.8 
32.6 
19 
4.5695 
-18.3 
132.7 
144.5 
10.8 
27.2 
20 
4.7966 
-18.9 
-118.6 
155.3 
16.7 
15.2 
21 
5.0066 
-16.6 
-154.1 
102 
171.7 
146 
22 
5.3043 
-19.9 
126.5 
-151.8 
22.7 
150.7 
23 
9.6586 
-29.7 
-56.2 
55.2 
144.9 
156.1 
Per-Cluster Parameters 
Parameter 
cASD in [°] 
cASA in [°] 
cZSD in [°] 
cZSA in [°] 
XPR in [dB] 
Value 
5 
11 
3 
3 
10 
 
Table 7.7.1-2. CDL-B 
Cluster # 
Normalized delay 
Power in [dB] 
AOD in [°] 
AOA in [°] 
ZOD in [°] 
ZOA in [°] 
1 
0.0000 
0 
9.3 
-173.3 
105.8 
78.9 
2 
0.1072 
-2.2 
9.3 
-173.3 
105.8 
78.9 
3 
0.2155 
-4 
9.3 
-173.3 
105.8 
78.9 
4 
0.2095 
-3.2 
-34.1 
125.5 
115.3 
63.3 
5 
0.2870 
-9.8 
-65.4 
-88.0 
119.3 
59.9 
6 
0.2986 
-1.2 
-11.4 
155.1 
103.2 
67.5 
7 
0.3752 
-3.4 
-11.4 
155.1 
103.2 
67.5 
8 
0.5055 
-5.2 
-11.4 
155.1 
103.2 
67.5 
9 
0.3681 
-7.6 
-67.2 
-89.8 
118.2 
82.6 
10 
0.3697 
-3 
52.5 
132.1 
102.0 
66.3 
11 
0.5700 
-8.9 
-72 
-83.6 
100.4 
61.6 
12 
0.5283 
-9 
74.3 
95.3 
98.3 
58.0 
13 
1.1021 
-4.8 
-52.2 
103.7 
103.4 
78.2 
14 
1.2756 
-5.7 
-50.5 
-87.8 
102.5 
82.0 
15 
1.5474 
-7.5 
61.4 
-92.5 
101.4 
62.4 
16 
1.7842 
-1.9 
30.6 
-139.1 
103.0 
78.0 
17 
2.0169 
-7.6 
-72.5 
-90.6 
100.0 
60.9 
18 
2.8294 
-12.2 
-90.6 
58.6 
115.2 
82.9 
19 
3.0219 
-9.8 
-77.6 
-79.0 
100.5 
60.8 
20 
3.6187 
-11.4 
-82.6 
65.8 
119.6 
57.3 
21 
4.1067 
-14.9 
-103.6 
52.7 
118.7 
59.9 
22 
4.2790 
-9.2 
75.6 
88.7 
117.8 
60.1 
23 
4.7834 
-11.3 
-77.6 
-60.4 
115.7 
62.3 
Per-Cluster Parameters 
Parameter 
cASD in [°] 
cASA in [°] 
cZSD in [°] 
cZSA in [°] 
XPR in [dB] 
Value 
10 
22 
3 
7 
8 
 


---

## Page 70

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
69
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.7.1-3. CDL-C 
Cluster # 
Normalized delay 
Power in [dB] 
AOD in [°] 
AOA in [°] 
ZOD in [°] 
ZOA in [°] 
1 
0 
-4.4 
-46.6 
-101 
97.2 
87.6 
2 
0.2099 
-1.2 
-22.8 
120 
98.6 
72.1 
3 
0.2219 
-3.5 
-22.8 
120 
98.6 
72.1 
4 
0.2329 
-5.2 
-22.8 
120 
98.6 
72.1 
5 
0.2176 
-2.5 
-40.7 
-127.5 
100.6 
70.1 
6 
0.6366 
0 
0.3 
170.4 
99.2 
75.3 
7 
0.6448 
-2.2 
0.3 
170.4 
99.2 
75.3 
8 
0.6560 
-3.9 
0.3 
170.4 
99.2 
75.3 
9 
0.6584 
-7.4 
73.1 
55.4 
105.2 
67.4 
10 
0.7935 
-7.1 
-64.5 
66.5 
95.3 
63.8 
11 
0.8213 
-10.7 
80.2 
-48.1 
106.1 
71.4 
12 
0.9336 
-11.1 
-97.1 
46.9 
93.5 
60.5 
13 
1.2285 
-5.1 
-55.3 
68.1 
103.7 
90.6 
14 
1.3083 
-6.8 
-64.3 
-68.7 
104.2 
60.1 
15 
2.1704 
-8.7 
-78.5 
81.5 
93.0 
61.0 
16 
2.7105 
-13.2 
102.7 
30.7 
104.2 
100.7 
17 
4.2589 
-13.9 
99.2 
-16.4 
94.9 
62.3 
18 
4.6003 
-13.9 
88.8 
3.8 
93.1 
66.7 
19 
5.4902 
-15.8 
-101.9 
-13.7 
92.2 
52.9 
20 
5.6077 
-17.1 
92.2 
9.7 
106.7 
61.8 
21 
6.3065 
-16 
93.3 
5.6 
93.0 
51.9 
22 
6.6374 
-15.7 
106.6 
0.7 
92.9 
61.7 
23 
7.0427 
-21.6 
119.5 
-21.9 
105.2 
58 
24 
8.6523 
-22.8 
-123.8 
33.6 
107.8 
57 
Per-Cluster Parameters 
Parameter 
cASD in [°] 
cASA in [°] 
cZSD in [°] 
cZSA in [°] 
XPR in [dB] 
Value 
2 
15 
3 
7 
7 
 
Table 7.7.1-4. CDL-D. 
Cluster # 
Cluster PAS 
Normalized Delay Power in [dB] AOD in [°] AOA in [°] ZOD in [°] ZOA in [°] 
1 
Specular(LOS path) 
0 
-0.2 
0 
-180 
98.5 
81.5 
Laplacian 
0 
-13.5 
0 
-180 
98.5 
81.5 
2 
Laplacian 
0.035 
-18.8 
89.2 
89.2 
85.5 
86.9 
3 
Laplacian 
0.612 
-21 
89.2 
89.2 
85.5 
86.9 
4 
Laplacian 
1.363 
-22.8 
89.2 
89.2 
85.5 
86.9 
5 
Laplacian 
1.405 
-17.9 
13 
163 
97.5 
79.4 
6 
Laplacian 
1.804 
-20.1 
13 
163 
97.5 
79.4 
7 
Laplacian 
2.596 
-21.9 
13 
163 
97.5 
79.4 
8 
Laplacian 
1.775 
-22.9 
34.6 
-137 
98.5 
78.2 
9 
Laplacian 
4.042 
-27.8 
-64.5 
74.5 
88.4 
73.6 
10 
Laplacian 
7.937 
-23.6 
-32.9 
127.7 
91.3 
78.3 
11 
Laplacian 
9.424 
-24.8 
52.6 
-119.6 
103.8 
87 
12 
Laplacian 
9.708 
-30.0 
-132.1 
-9.1 
80.3 
70.6 
13 
Laplacian 
12.525 
-27.7 
77.2 
-83.8 
86.5 
72.9 
Per-Cluster Parameters 
Parameter 
cASD in [°] 
cASA in [°] 
cZSD in [°] 
cZSA in [°] 
XPR in [dB] 
Value 
5 
8 
3 
3 
11 
 


---

## Page 71

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
70
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.7.1-5. CDL-E. 
Cluster # 
Cluster PAS 
Normalized Delay Power in [dB] AOD in [°] AOA in [°] ZOD in [°] ZOA in [°] 
1 
Specular (LOS path) 
0.000 
-0.03 
0 
-180 
99.6 
80.4 
Laplacian 
0.000 
-22.03 
0 
-180 
99.6 
80.4 
2 
Laplacian 
0.5133  
-15.8 
57.5 
18.2 
104.2 
80.4 
3 
Laplacian 
0.5440 
-18.1 
57.5 
18.2 
104.2 
80.4 
4 
Laplacian 
0.5630 
-19.8 
57.5 
18.2 
104.2 
80.4 
5 
Laplacian 
0.5440 
-22.9 
-20.1 
101.8 
99.4 
80.8 
6 
Laplacian 
0.7112 
-22.4 
16.2 
112.9 
100.8 
86.3 
7 
Laplacian 
1.9092 
-18.6 
9.3 
-155.5 
98.8 
82.7 
8 
Laplacian 
1.9293 
-20.8 
9.3 
-155.5 
98.8 
82.7 
9 
Laplacian 
1.9589 
-22.6 
9.3 
-155.5 
98.8 
82.7 
10 
Laplacian 
2.6426 
-22.3 
19 
-143.3 
100.8 
82.9 
11 
Laplacian 
3.7136 
-25.6 
32.7 
-94.7 
96.4 
88 
12 
Laplacian 
5.4524 
-20.2 
0.5 
147 
98.9 
81 
13 
Laplacian 
12.0034 
-29.8 
55.9 
-36.2 
95.6 
88.6 
14 
Laplacian 
20.6419 
-29.2 
57.6 
-26 
104.6 
78.3 
Per-Cluster Parameters 
Parameter 
cASD in [°] 
cASA in [°] 
cZSD in [°] 
cZSA in [°] 
XPR in [dB] 
Value 
5 
11 
3 
7 
8 
 
7.7.2 
Tapped Delay Line (TDL) models 
The TDL models for simplified evaluations, e.g., for non-MIMO evaluations, are defined for the full frequency range 
from 0.5 GHz to 100 GHz with a maximum bandwidth of 2 GHz.  
Three TDL models, namely TDL-A, TDL-B and TDL-C, are constructed to represent three different channel profiles 
for NLOS while TDL-D and TDL-E are constructed for LOS, the parameters of which can be found respectively in 
Table 7.7.2-1, Table 7.7.2-2 , Table 7.7.2-3, Table 7.7.2-4 and Table 7.7.2-5.  
The Doppler spectrum for each tap is characterized by a classical (Jakes) spectrum shape and a maximum Doppler shift 
fD where 
0
λ
v
f D =
. Due to the presence of a LOS path, the first tap in TDL-D and TDL-E follows a Ricean fading 
distribution. For those taps the Doppler spectrum additionally contains a peak at the Doppler shift fS = 0.7 fD with an 
amplitude such that the resulting fading distribution has the specified K-factor. 
Each TDL model can be scaled in delay so that the model achieves a desired RMS delay spread, according to the 
procedure described in Subclause 7.7.3.  
For LOS channel models, the K-factor of TDL-D and TDL-E can be set to a desired value following the procedure 
described in Subclause 7.7.6. 


---

## Page 72

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
71
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.7.2-1. TDL-A 
Tap # 
Normalized delay 
Power in [dB] 
Fading distribution 
1 
0.0000 
-13.4 
Rayleigh 
2 
0.3819 
0 
Rayleigh 
3 
0.4025 
-2.2 
Rayleigh 
4 
0.5868 
-4 
Rayleigh 
5 
0.4610 
-6 
Rayleigh 
6 
0.5375 
-8.2 
Rayleigh 
7 
0.6708 
-9.9 
Rayleigh 
8 
0.5750 
-10.5 
Rayleigh 
9 
0.7618 
-7.5 
Rayleigh 
10 
1.5375 
-15.9 
Rayleigh 
11 
1.8978 
-6.6 
Rayleigh 
12 
2.2242 
-16.7 
Rayleigh 
13 
2.1718 
-12.4 
Rayleigh 
14 
2.4942 
-15.2 
Rayleigh 
15 
2.5119 
-10.8 
Rayleigh 
16 
3.0582 
-11.3 
Rayleigh 
17 
4.0810 
-12.7 
Rayleigh 
18 
4.4579 
-16.2 
Rayleigh 
19 
4.5695 
-18.3 
Rayleigh 
20 
4.7966 
-18.9 
Rayleigh 
21 
5.0066 
-16.6 
Rayleigh 
22 
5.3043 
-19.9 
Rayleigh 
23 
9.6586 
-29.7 
Rayleigh 
 
Table 7.7.2-2. TDL-B 
Tap # 
Normalized delay 
Power in [dB] 
Fading distribution 
1 
0.0000 
0 
Rayleigh 
2 
0.1072 
-2.2 
Rayleigh 
3 
0.2155 
-4 
Rayleigh 
4 
0.2095 
-3.2 
Rayleigh 
5 
0.2870 
-9.8 
Rayleigh 
6 
0.2986 
-1.2 
Rayleigh 
7 
0.3752 
-3.4 
Rayleigh 
8 
0.5055 
-5.2 
Rayleigh 
9 
0.3681 
-7.6 
Rayleigh 
10 
0.3697 
-3 
Rayleigh 
11 
0.5700 
-8.9 
Rayleigh 
12 
0.5283 
-9 
Rayleigh 
13 
1.1021 
-4.8 
Rayleigh 
14 
1.2756 
-5.7 
Rayleigh 
15 
1.5474 
-7.5 
Rayleigh 
16 
1.7842 
-1.9 
Rayleigh 
17 
2.0169 
-7.6 
Rayleigh 
18 
2.8294 
-12.2 
Rayleigh 
19 
3.0219 
-9.8 
Rayleigh 
20 
3.6187 
-11.4 
Rayleigh 
21 
4.1067 
-14.9 
Rayleigh 
22 
4.2790 
-9.2 
Rayleigh 
23 
4.7834 
-11.3 
Rayleigh 
 


---

## Page 73

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
72
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.7.2-3. TDL-C 
Tap # 
Normalized delays 
Power in [dB] 
Fading distribution 
1 
0 
-4.4 
Rayleigh 
2 
0.2099 
-1.2 
Rayleigh 
3 
0.2219 
-3.5 
Rayleigh 
4 
0.2329 
-5.2 
Rayleigh 
5 
0.2176 
-2.5 
Rayleigh 
6 
0.6366 
0 
Rayleigh 
7 
0.6448 
-2.2 
Rayleigh 
8 
0.6560 
-3.9 
Rayleigh 
9 
0.6584 
-7.4 
Rayleigh 
10 
0.7935 
-7.1 
Rayleigh 
11 
0.8213 
-10.7 
Rayleigh 
12 
0.9336 
-11.1 
Rayleigh 
13 
1.2285 
-5.1 
Rayleigh 
14 
1.3083 
-6.8 
Rayleigh 
15 
2.1704 
-8.7 
Rayleigh 
16 
2.7105 
-13.2 
Rayleigh 
17 
4.2589 
-13.9 
Rayleigh 
18 
4.6003 
-13.9 
Rayleigh 
19 
5.4902 
-15.8 
Rayleigh 
20 
5.6077 
-17.1 
Rayleigh 
21 
6.3065 
-16 
Rayleigh 
22 
6.6374 
-15.7 
Rayleigh 
23 
7.0427 
-21.6 
Rayleigh 
24 
8.6523 
-22.8 
Rayleigh 
 
Table 7.7.2-4. TDL-D. 
Tap # 
Normalized delay 
Power in [dB] 
Fading distribution 
1 
0 
-0.2 
LOS path 
0 
-13.5 
Rayleigh 
2 
0.035 
-18.8 
Rayleigh 
3 
0.612 
-21 
Rayleigh 
4 
1.363 
-22.8 
Rayleigh 
5 
1.405 
-17.9 
Rayleigh 
6 
1.804 
-20.1 
Rayleigh 
7 
2.596 
-21.9 
Rayleigh 
8 
1.775 
-22.9 
Rayleigh 
9 
4.042 
-27.8 
Rayleigh 
10 
7.937 
-23.6 
Rayleigh 
11 
9.424 
-24.8 
Rayleigh 
12 
9.708 
-30.0 
Rayleigh 
13 
12.525 
-27.7 
Rayleigh 
NOTE: 
The first tap follows a Ricean distribution with a K-factor of K1 = 13.3 dB and a mean power of 0dB. 
 


---

## Page 74

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
73
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.7.2-5. TDL-E. 
Tap # 
Normalized delay 
Power in [dB] 
Fading distribution 
1 
0 
-0.03 
LOS path 
0 
-22.03 
Rayleigh 
2 
0.5133  
-15.8 
Rayleigh 
3 
0.5440 
-18.1 
Rayleigh 
4 
0.5630 
-19.8 
Rayleigh 
5 
0.5440 
-22.9 
Rayleigh 
6 
0.7112 
-22.4 
Rayleigh 
7 
1.9092 
-18.6 
Rayleigh 
8 
1.9293 
-20.8 
Rayleigh 
9 
1.9589 
-22.6 
Rayleigh 
10 
2.6426 
-22.3 
Rayleigh 
11 
3.7136 
-25.6 
Rayleigh 
12 
5.4524 
-20.2 
Rayleigh 
13 
12.0034 
-29.8 
Rayleigh 
14 
20.6519 
-29.2 
Rayleigh 
NOTE: 
The first tap follows a Ricean distribution with a K-factor of K1 = 22 dB and a mean power of 0dB. 
 
7.7.3 
Scaling of delays 
The RMS delay spread values of both CDL and TDL models are normalized and they can be scaled in delay so that a 
desired RMS delay spread can be achieved. The scaled delays can be obtained according to the following equation:  
 
desired
model
,
scaled
,
DS
⋅
=
n
n
τ
τ
 
(7.7-1) 
in which 
model
,n
τ
 is the normalized delay value of the nth cluster in a CDL or a TDL model  
scaled
,n
τ
 is the new delay value (in [ns]) of the nth cluster 
desired
DS
 is the wanted delay spread (in [ns]) 
The example scaling parameters are selected according to Table 7.7.3-1 where the values have been chosen such that 
the RMS delay spreads span the range observed in measurements corresponding to the typical 5G evaluation scenarios. 
For information purposes, examples of such RMS delay spreads for the different scenarios are given in Table 7.7.3-2 
where the "short-delay profile" corresponds to the median RMS delay spread for LOS scenarios, while "normal-delay 
profile" and "long-delay profile" correspond to the median and the 90th percentile RMS delay spread for NLOS 
scenarios according to the channel parameters in Table 7.5-6. It can therefore be understood that a particular RMS delay 
spread in Table 7.7.3-1 may occur in any scenario; however certain values may be more likely in some scenarios than in 
others.  
The example parameters given in Table 7.7.3-1 does not preclude the use of other scaling values if this is found 
appropriate, for instance if additional scenarios are introduced or if e.g. the effect of beamforming needs to be captured 
in a TDL. Both of these examples can potentially result in an increased range of experienced RMS delay spreads. 
Table 7.7.3-1. Example scaling parameters for CDL and TDL models. 
Model 
desired
DS
 
Very short delay spread 
10 ns 
Short delay spread 
30 ns 
Nominal delay spread 
100 ns 
Long delay spread 
300 ns 
Very long delay spread 
1000 ns 
 


---

## Page 75

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
74
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.7.3-2. Scenario specific scaling factors - for information only 
Proposed Scaling Factor 
desired
DS
 in [ns] 
Frequency [GHz] 
2 
6 
15 
28 
39 
60 
70 
Indoor office 
Short-delay profile 
20 
16 
16  
16  
16  
16  
16  
Normal-delay profile 
39 
30 
24 
20 
18 
16 
16 
Long-delay profile 
59 
53 
47 
43 
41 
38 
37 
UMi Street-canyon 
Short-delay profile 
65 
45 
37 
32 
30 
27 
26  
Normal-delay profile 
129 
93 
76 
66 
61 
55 
53 
Long-delay profile 
634 
316 
307 
301 
297 
293 
291 
UMa 
Short-delay profile 
93 
93 
85 
80  
78 
75 
74 
Normal-delay profile 
363 
363 
302 
266 
249 
228 
221 
Long-delay profile 
1148 
1148  
955 
841 
786 
720 
698 
RMa & RMa O2I 
Short-delay profile 
32 
32 
N/A 
N/A 
N/A 
N/A 
N/A 
Normal-delay profile 
37 
37 
N/A 
N/A 
N/A 
N/A 
N/A 
Long-delay profile 
153 
153 
N/A 
N/A 
N/A 
N/A 
N/A 
UMi / UMa O2I 
Normal-delay profile 
240 
Long-delay profile 
616 
 
7.7.4 
Spatial filter for generating TDL channel model 
The TDL models described in Subclause 7.7.2 are generated from the CDL models assuming ideal isotropic antennas at 
both Tx and Rx. It is also possible to generate TDL models by assuming non-isotropic antennas like directive horn 
antennas or array antennas. 
The basic idea to generate a TDL model based on a filtered CDL model is shown in Figure 7.7.4-1 below. 
 
Figure 7.7.4-1 The basic idea for filtering the CDL model to TDL model. 
7.7.4.1 
Exemplary filters/antenna patterns 
Note that any filter/pattern can be applied on a CDL to derive a TDL for evaluating directional algorithms.  
Example 1: Isotropic pattern 
 
(
)
1
,
}
,
{
=
′
′
′
φ
θ
rx
tx
A
 
(7.7-2) 
Example 2: Rectangular mask 
 
(
)
⎪⎩
⎪⎨
⎧
≤
′
≤
°
−
′
=
′
′
′
otherwise.
,0
2
BW
&
2
BW
90
,1
BW
,
,
}
,
{
φ
θ
φ
θ
rx
tx
A
 
(7.7-3) 
with BW  denotes beamwidth. 
Example 3: Simplified antenna pattern given in [ITU-R M.2135] 


---

## Page 76

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
75
3GPP TR 38.901 version 14.3.0 Release 14
 
Figure 7.7.4-2 Simplified antenna pattern [ITU-R M.2135]. 
7.7.4.2 
Generation procedure 
1. The following steps are needed to generate tapped delay line (TDL) models:Choose a CDL model (e.g. CDL-A). 
Note that the models may be scaled according to Subclause 7.7.5.1 prior to the filtering in order to represent 
different angular spreads. 
2. Choose spatial filters 
tx
A′  and 
rx
A′  defined in LCS 
3. Transform the spatial filter into GCS to obtain 
tx
A  and 
rx
A  such that the pointing direction (
)
p
p φ
θ ,
 is 
centered within the filter. The pointing direction may be defined 
a. by the dominant path 
)
,
(
)
,
(
i
i
P
P
φ
θ
φ
θ
=
 with 
(
)
CDL
max
arg
n
n P
i =
, where 
CDL
nP
 denotes the CDL 
cluster power values 
b. Or an arbitrary direction 
4. Calculate TDL cluster power values 
TDL
nP
 given the following equation 
 
(
)
(
)
AOD
,
ZOD
,
AOA
,
ZOA
,
CDL
TDL
,
,
n
n
tx
n
n
rx
n
n
A
A
P
P
φ
θ
φ
θ
=
 
(7.7-4) 
 
7.7.5 
Extension for MIMO simulations 
Extended MIMO link-level channel models can be constructed according to two alternative methods described in the 
following.  
7.7.5.1 
CDL extension: Scaling of angles 
The angle values of CDL models are fixed, which is not very suitable for MIMO simulations for several reasons; The 
PMI statistics can become biased, and a fixed precoder may perform better than open-loop and on par with closed-loop 
or reciprocity beamforming. Furthermore, a CDL only represents a single channel realization. The predefined angle values 
in the CDL models can be generalized by introducing angular translation and scaling. By translation, mean angle can be 
changed to 
desired
,
φ
μ
 and angular spread can be changed by scaling. The translated and scaled ray angles can be obtained 
according to the following equation: 
 
(
)
desired
,
model
,
model
,
model
desired
scaled
,
AS
AS
φ
φ
μ
μ
φ
φ
+
−
=
n
n
 
(7.7-5) 
in which: 


---

## Page 77

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
76
3GPP TR 38.901 version 14.3.0 Release 14
model
,
nφ
 
is the tabulated CDL ray angle 
model
AS
 is the rms angular spread of the tabulated CDL including the offset ray angles, calculated using the 
angular spread definition in Annex A 
model
,
φ
μ
 is the mean angle of the tabulated CDL, calculated using the definition in Annex A 
desired
,
φ
μ
 is the desired mean angle 
desired
AS
 is the desired rms angular spread 
scaled
,
nφ
 
is the resulting scaled ray angle. 
The angular scaling is applied on the ray angles including offsets from the tabulated cluster angles. Typical angular 
spreads for different scenarios can be obtained from the system-level model. 
Example scaling values are:  
- 
AOD spread (ASD) for each CDL model: {5, 10, 15, 25} degrees.  
- 
AOA spread (ASA) for each CDL model: {30, 45, 60} degrees.  
- 
ZOA spread (ZSA) for each CDL model: {5, 10, 15} degrees. 
- 
ZOD spread (ZSD) for each CDL model: {1, 3, 5} degrees. 
The angular scaling and translation can be applied to some or all of the azimuth and zenith angles of departure and arrival. 
Note: The azimuth angles may need to be wrapped around to be within [0, 360] degrees, while the zenith angles may need 
to be clipped to be within [0, 180] degrees.  
7.7.5.2 
TDL extension: Applying a correlation matrix 
The TDLs and the spatial-filtered TDLs can be used with the correlation matrices for MIMO link-level simulations. 
Typical correlation parameters can be derived from 1) delay & angular scaled CDLs with antenna array assumptions, 2) 
system-level model with antenna array assumptions, or 3) by selecting extreme cases, e.g. uncorrelated, highly 
correlated etc. For example, these following options can be considered: 
1) Zero correlation (IID channel coefficients) can be used for any number of antenna elements 
2) The correlation matrix construction method from 3GPP TS36.101/104 [15][16] can be used for linear and planar 
(single- or dual-polarized) arrays. 
- 
Other correlation parameters α, β, γ than those specified in 3GPP TS36.101/104 [15][16] and extensions to 
larger antenna arrays can be considered. For typical scenarios, α and β will be in the range 0-1 
- 
A representative set of values is {0,0.7,0.9,0.99} 
Note: 
This approach can be applied to TDLs derived from spatially filtered CDLs to emulate hybrid BF system 
Note: 
Other methodologies could also be developed, e.g.  
- 
extending the 3GPP TS36.101/104 [15][16] procedure to planar arrays or more elements 
- 
using CDLs in combination with array assumptions to derive per-tap correlation matrices as in [17]. 
- 
using the system-level model in combination with array assumptions to derive per-tap or per-channel 
correlation matrices 
7.7.6 
K-factor for LOS channel models 
For the LOS channel models of CDL/TDL-D and CDL/TDL-E, the K-factor values may be changed by the user. Mean 
and standard deviation of K-factor values can be found in Table 7.5-6, although other values may also be used. 


---

## Page 78

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
77
3GPP TR 38.901 version 14.3.0 Release 14
If the K-factor of a model shall be changed to 
desired
K
 [dB], the cluster powers for the Laplacian clusters (in case of 
CDL) or the tap powers for the Rayleigh fading taps (in case of TDL) are determined by 
 
model
desired
model
,
scaled
,
K
K
P
P
n
n
+
−
=
, 
(7.7.6-1) 
where 
scaled
,
nP
 and 
model
,
nP
 denote the scaled and the model path power (as given in the tables) of tap/cluster n . The 
model's K-factor 
model
K
 is defined as 
 
⎟
⎠
⎞
⎜
⎝
⎛
−
=
∑
=
N
n
P
P
K
1
10
10
LOS
model
1,
model
model
n,
10
log
10
. 
(7.7.6-2) 
After scaling the powers, the delay spread needs to be re-normalized. This is done through the two steps below. 
1) Calculate the actual RMS delay spread after the K-factor adjustment. 
2) Divide the delays by that value to obtain DS = 1. 
7.8 
Channel model calibration 
7.8.1 
Large scale calibration  
For large scale calibration, fast fading is not modeled. The calibration parameters can be found in Table 7.8-1. The 
calibration results based on TR 38.900 V14.0.0 can be found in R1-165974. 
Table 7.8-1: Simulation assumptions for large scale calibration 
Parameter 
Values 
Scenarios  
UMa, UMi-Street Canyon, Indoor-office (open office) 
Sectorization 
3 sectors per cell site: 30, 150 and 270 degrees 
BS antenna configurations 
Mg = Ng = 1; (M,N,P) = (10, 1, 1), dV = 0.5λ  
BS port mapping 
The 10 elements are mapped to a single CRS port 
BS antenna electrical downtilting 
102 degrees for UMa and UMi Street Canyon 
110 degrees for indoor 
Antenna virtualization 
DFT precoding according to TR 36.897 with application of panning and tilting 
angles 
BS Tx power 
44 dBm for UMi-Street Canyon, 49 for UMa at 6GHz 
35 dBm at 30GHz and 70 GHz for UMa and UMi-Street canyon 
24 dBm for Indoor for all carrier frequencies 
Bandwidth 
20MHz for 6GHz, and 100MHz for 30GHz and 70 GHz  
UT antenna configurations 
1 element (vertically polarized), Isotropic antenna gain pattern 
Handover margin (for calibration) 
0dB 
UT distribution  
Following TR36.873 for UMa and UMi, (3D dropping) 
uniform dropping for indoor with minimum distance (2D) of 0 m 
UT attachment 
Based on pathloss considering LOS angle 
UT noise figure 
9 dB 
Fast fading channel 
Fast fading channel is not modelled 
O2I penetration loss 
50% low loss and 50% high loss 
Carrier Frequency 
6 GHz, 30 GHz, 70GHz 
Wrapping method for UMa and 
UMi 
geographical distance based wrapping (mandatory) 
radio distance (optional) 
Metrics 
1) Coupling loss – serving cell (based on LOS pathloss) 
2) Geometry (based on LOS pathloss) with and without white noise 
 


---

## Page 82

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
81
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.8-6: Simulation assumptions for calibration for blockage 
Parameter 
Values 
Scenarios 
UMi-street Canyon 
Carrier Frequency 
30 GHz 
BS antenna 
configurations 
M = 4, N = 4, P = 2, Mg = 1, Ng = 2, dH = dV = 0.5λ, dH,g = dV,g = 2.5λ  
BS port mapping 
all 16 elements for each polarization on each panel are mapped to a single CRS port; panning 
angles of the two subarrays: (0,0) degs; same downtilt angles as used for the large-scale 
calibrations 
Calibration method 
For Model A: 
Drop multiple users in the multiple cells, and collect the following metrics 1) – 3) for each user 
after attachment. Optional self-blocking feature is made mandatory in the Landscape mode only 
for calibration purposes. 
For Model B:  
Drop a BS in (0,0,30) and a UT in (100,0,1.5),  
Jump directly to Step 11 and replace the channel with CDL-E. 
Drop a blocking screen of size h=10m, w = 2m in (80,10,1.5) 
Move the UT from (100,0,1.5) to (100,20,1.5) in small increments. For each UT position, 
translate all the AODs and AOAs of CDL-E such that the specular (LOS path) of CDL-E is 
pointing along the direct path between the BS and UT. 
Collect metric 4) 
Metrics 
1) CDF of coupling loss (serving cell) 
2) Wideband SINR before receiver – determined from RSRP (formula) from CRS port 0  
3) CDF of ASA from the serving cell 
4) RSRP as a function of UT position 
 
8 
Map-based hybrid channel model (Alternative 
channel model methodology) 
Map-based hybrid model is composed of a deterministic component following, e.g., METIS work [6] and a stochastic 
component following mainly the model described in clause 7. The channel model methodology described in this clause 
is an alternative to the methodology specified in clause 7, and can be used if:  
- 
The system performance is desired to be evaluated or predicted with the use of digital map to take into account 
the impacts from environmental structures and materials. 
The map-based hybrid model defined in this clause is not calibrated and can be used per company basis.  
8.1 
Coordinate system 
The same coordinate system as defined in Subclause 7.1 is applied.  
8.2 
Scenarios 
The same scenarios as in Subclause 7.2 can be applied.  
8.3 
Antenna modelling 
The same antenna modelling as defined in Subclause 7.3 can be applied.  
8.4 
Channel generation 
The radio channels are created using the deterministic ray-tracing upon a digitized map and emulating certain stochastic 
components according to the statistic parameters listed in Tables 7.5-6 to 7.5-10 [Note: Not all parameters listed in 
these tables are used in hybrid model]. The channel realizations are obtained by a step-wise procedure illustrated in 


---

## Page 94

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
93
3GPP TR 38.901 version 14.3.0 Release 14
Annex B: Change history 
 
Change history 
Date 
Meeting 
TDoc 
CR 
Rev Cat Subject/Comment 
New 
version 
2017-02 RAN1#88 R1-1703641  
 
 
Skeleton TR based on TR 38.900 v14.2.0, adding new changes 
(from R1-1701231, R1-1701406, R1-1701410, R1-1701411, R1-
1701412, R1-1701413, R1-1701414, R1-1701416, R1-1701417 and 
R1-1701425) to have a TR applicable for the frequency range 0.5 to 
100 GHz 
0.0.1 
2017-02 RAN1#88 R1-1704145  
 
 
Adding new agreements (from R1-1702701, R1-1703635, R1-
1703873, R1-1703358, R1-1702703, R1-1703637, R1-1703354, R1-
1703458, R1-1703647, R1-1701936) and reflecting comments from 
RAN1 e-mail discussions [88-17]. 
0.1.0 
2017-02 
RAN#75 
RP-170394  
 
 
Submitted to RAN for information 
1.0.0 
2017-03 
RAN#75 
RP-170737  
 
 
Add TR number further to the approval of revised SID in RP-170379. 
Submitted to RAN for one step approval 
1.0.1 
2017-03 
RAN#75 
 
 
 
 
MCC clean-up – Further to RAN#75 decision, TR goes under 
change control as Rel-14  
14.0.0 
2017-06 
RAN#76 
RP-171208 0001 
- 
F 
Correction on site specific effective height for TR38.901 
14.1.0 
2017-06 
RAN#76 
RP-171208 0003 
- 
F 
Correction for LOS probability 
14.1.0 
2017-06 
RAN#76 
RP-171208 0004 
- 
F 
Correction for scaling factor for ZOD generation 
14.1.0 
2017-06 
RAN#76 
RP-171208 0005 
- 
F 
Correction for modelling of intra-cluster angular and delay spreads 
14.1.0 
2017-06 
RAN#76 
RP-171208 0007 
- 
F 
TR38.901_CR_LCS_Radiation_Field_Notation 
14.1.0 
2017-06 
RAN#76 
RP-171208 0008 
- 
F 
TR38.901_CR_Mean_angle_definition 
14.1.0 
2017-06 
RAN#76 
RP-171208 0009 
- 
F 
TR38.901_CR_O2I_penetration_loss 
14.1.0 
2017-06 
RAN#76 
RP-171208 0010 
1 
F 
TR38.901_CR_Correction_on_Rural_LSP 
14.1.0 
2017-06 
RAN#76 
RP-171208 0011 
1 
F 
Clarification for spatial consistency procedure 
14.1.0 
2017-06 
RAN#76 
RP-171208 0013 
- 
F 
TR38.901_CR_Scenarios_in_Simulation_Assumptions 
14.1.0 
2017-06 
RAN#76 
RP-171208 0014 
- 
F 
TR38.901_CR_TDL_Spatial_Filter 
14.1.0 
2017-06 
RAN#76 
RP-171208 0015 
- 
F 
Correction of spatial-consistency UE mobility modelling Procedure A 
14.1.0 
2017-07 
 
 
 
 
 
MCC: UMa LOS probability in Table 7.4-2 is made fully visible 
14.1.1 
2017-09 
RAN#77 
RP-171648 0016 
- 
F 
Correction on the formula of Annex A 
14.2.0 
2017-09 
RAN#77 
RP-171648 0018 
2 
F 
Correction on cross polarization power ratios in TR 38.901 
14.2.0 
2017-09 
RAN#77 
RP-171648 0019 
1 
F 
TR38.901_CR_Spatially-consistent_UT_modelling 
14.2.0 
2017-09 
RAN#77 
RP-171648 0020 
1 
F 
TR38.901_CR_Calibraiton_Results 
14.2.0 
2017-12 
RAN#78 
RP-172687 0022 
- 
F 
Correction on 3D-InH channel model in TR 38.901 
14.3.0 
 
 
 


---


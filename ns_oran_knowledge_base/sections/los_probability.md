# Section: Los Probability

> Extracted from 3GPP TR 38.901 — pages: [4, 9, 10, 12, 21, 22, 25, 27, 28, 29, 33, 35, 36, 38, 39, 41, 44, 46, 48, 50, 51, 54, 55, 56, 59, 60, 61, 63, 64, 67, 71, 74, 81, 84, 85, 86, 87, 88, 91, 94]

---

## Page 4

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
3
3GPP TR 38.901 version 14.3.0 Release 14
Contents 
Intellectual Property Rights ................................................................................................................................ 2 
Foreword ............................................................................................................................................................. 2 
Modal verbs terminology .................................................................................................................................... 2 
Foreword ............................................................................................................................................................. 5 
1 
Scope ........................................................................................................................................................ 6 
2 
References ................................................................................................................................................ 6 
3 
Definitions, symbols and abbreviations ................................................................................................... 7 
3.1 
Definitions .......................................................................................................................................................... 7 
3.2 
Symbols .............................................................................................................................................................. 7 
3.3 
Abbreviations ..................................................................................................................................................... 8 
4 
Introduction .............................................................................................................................................. 9 
5 
General ................................................................................................................................................... 10 
6 
Status/expectation of existing information on high frequencies ............................................................ 10 
6.1 
Channel modelling works outside of 3GPP ...................................................................................................... 10 
6.2 
Scenarios of interest ......................................................................................................................................... 12 
6.3 
Channel measurement capabilities ................................................................................................................... 12 
6.4 
Modelling objectives ........................................................................................................................................ 13 
7 
Channel model(s) for 0.5-100 GHz ........................................................................................................ 14 
7.1 
Coordinate system ............................................................................................................................................ 14 
7.1.1 
Definition .................................................................................................................................................... 14 
7.1.2 
Local and global coordinate systems .......................................................................................................... 14 
7.1.3 
Transformation from a LCS to a GCS ........................................................................................................ 15 
7.1.4 
Transformation from an LCS to a GCS for downtilt angle only ................................................................. 18 
7.2 
Scenarios .......................................................................................................................................................... 19 
7.3 
Antenna modelling ........................................................................................................................................... 21 
7.3.1 
Antenna port mapping ................................................................................................................................ 22 
7.3.2 
Polarized antenna modelling ....................................................................................................................... 23 
7.4 
Pathloss, LOS probability and penetration modelling ...................................................................................... 24 
7.4.1 
Pathloss ....................................................................................................................................................... 24 
7.4.2 
LOS probability .......................................................................................................................................... 28 
7.4.3 
O2I penetration loss .................................................................................................................................... 28 
7.4.3.1 
O2I building penetration loss ................................................................................................................ 28 
7.4.3.2 
O2I car penetration loss ........................................................................................................................ 30 
7.4.4 
Autocorrelation of shadow fading .............................................................................................................. 30 
7.5 
Fast fading model ............................................................................................................................................. 30 
7.6 
Additional modelling components ................................................................................................................... 45 
7.6.1 
Oxygen absorption ...................................................................................................................................... 46 
7.6.2 
Large bandwidth and large antenna array ................................................................................................... 46 
7.6.2.1 
Modelling of the propagation delay ...................................................................................................... 46 
7.6.2.2 
Modelling of intra-cluster angular and delay spreads ........................................................................... 47 
7.6.3 
Spatial consistency ...................................................................................................................................... 48 
7.6.3.1 
Spatial consistency procedure ............................................................................................................... 48 
7.6.3.2 
Spatially-consistent UT mobility modelling ......................................................................................... 49 
7.6.3.3 
LOS/NLOS, indoor states and O2I parameters ..................................................................................... 53 
7.6.3.4 
Applicability of spatial consistency ...................................................................................................... 54 
7.6.4 
Blockage ..................................................................................................................................................... 55 
7.6.4.1 
Blockage model A ................................................................................................................................. 56 
7.6.4.2 
Blockage model B ................................................................................................................................. 58 
7.6.5 
Correlation modelling for multi-frequency simulations.............................................................................. 60 
7.6.5.1 Alternative channel generation method ................................................................................................................. 60 
7.6.6 
Time-varying Doppler shift ........................................................................................................................ 62 
7.6.7 
UT rotation.................................................................................................................................................. 63 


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

## Page 12

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
11
3GPP TR 38.901 version 14.3.0 Release 14
- 
Focused on university campus, street canyon, hotel lobby, backhaul, and D2D scenarios.  
ITU-R M Channel Models:  
- 
Addressed the propagation loss and atmospheric loss on mmW 
- 
Introduced enabling antenna array technology and semiconductor technology 
- 
Proposed deployment scenarios, focused on dense urban environment for high data rate service: indoor shopping 
mall, indoor enterprise, in home, urban hotspot in a square/street, mobility in city.  
COST2100 and COST IC1004 Channel Models:  
- 
Geometry-based stochastic channel model that reproduce the stochastic properties of MIMO channels over time, 
frequency and space. It is a cluster-level model where the statistics of the large scale parameters are always 
guaranteed in each series of channel instances.  
NYU WIRELESS Channel Models: 
- 
Conducted many urban propagation measurements on 28/38/60/73 GHz bands for both outdoor and indoor 
channels, measurements are continuing.  
- 
Proposed 3 areas for 5G mmWave channel modelling which are small modifications or extensions from 3GPP's 
current below 6GHz channel models  
- 
1) LOS/NLOS/blockage modelling (a squared exponential term); 2). Wideband power delay profiles (time 
clusters and spatial lobes for a simple extension to the existing 3GPP SSCM model); 3). Physics-based path loss 
model (using the existing 3GPP path loss equations, but simply replacing the "floating" optimization parameter 
with a deterministic 1 m "close-in" free space reference term in order to provide a standard and stable definition 
of "path loss exponent" across all different parties, scenarios, and frequencies).  
802.11 ad/ay Channel Models: 
- 
Conducted ray-tracing methodology on 60 GHz band indoor channels, including conference room, cubicle, 
living room scenarios 
- 
Intra cluster parameters were proposed in terms of ray excess delay and ray power distribution 
- 
Human blockage models were proposed in terms of blockage probability and blockage attenuation 
5G mmWave Channel Model Alliance: 
- 
Will provide a venue to promote fundamental research into measurement, analysis, identification of physical 
parameters, and statistical representations of mmWave propagation channels.  
- 
Divided into six collaborative working groups that include a Steering Committee; Modelling Methodology 
Group; Measurement Methodology Group; and groups that focus on defining and parameterizing Indoor, 
Outdoor, and Emerging Usage Scenarios.  
- 
Sponsored by Communications Technology Research Laboratory within the NIST.  
mmMAGIC:  
- 
Brings together major infrastructure vendors, major European operators, leading research institutes and 
universities, measurement equipment vendors and one SME.  
- 
Will undertake extensive radio channel measurements in the 6-100 GHz range. 
- 
Will develop and validate advanced channel models that will be used for rigorous validation and feasibility 
analysis of the proposed concepts and system, as well as for usage in regulatory and standards fora.  
IMT-2020 5G promotion association 
- 
Jointly established by three ministries of China based on the original IMT-Advanced promotion group 
- 
Members including the main operators, vendors, universities and research institutes in China 
- 
The major platform to promote 5G technology research in China and to facilitate international communication 
and cooperation 
QuaDRiGa (Fraunhofer HHI) 


---

## Page 21

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
20
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.2-1: Evaluation parameters for UMi-street canyon and UMa scenarios 
Parameters 
UMi - street canyon 
UMa 
Cell layout 
Hexagonal grid, 19 micro sites, 3 sectors 
per site (ISD = 200m) 
Hexagonal grid, 19 macro sites, 3 
sectors per site (ISD = 500m) 
BS antenna height 
BS
h
 
10m 
25m 
UT 
location 
Outdoor/indoor 
Outdoor and indoor 
Outdoor and indoor 
LOS/NLOS 
LOS and NLOS 
LOS and NLOS 
Height 
UT
h
 
Same as 3D-UMi in TR36.873 
Same as 3D-UMa in TR36.873 
Indoor UT ratio 
80% 
80% 
UT mobility (horizontal plane 
only) 
3km/h 
3km/h 
Min. BS - UT distance (2D) 
10m 
35m 
UT distribution (horizontal) 
Uniform 
Uniform 
 
Indoor-office 
Details on indoor-office scenarios are listed in Table 7.2-2 and presented in Figure 7.2-1. More details, if necessary, can 
be added to Figure 7.2-1.  
Table 7.2-2: Evaluation parameters for indoor-office scenarios 
Parameters 
Indoor - office  
open office 
Indoor - office  
mixed office 
Layout 
Room size 
(WxLxH) 
120mx50mx3m 
ISD 
20m 
BS antenna height 
BS
h
 
3 m (ceiling) 
UT location 
LOS/NLOS 
LOS and NLOS 
 
Height 
UT
h
 
1 m 
UT mobility (horizontal plane only) 
3 km/h 
Min. BS - UT distance (2D) 
0 
UT distribution (horizontal) 
Uniform 
Note: 
The only difference between the open office and mixed office models in this TR is the line of sight 
probability. 
 


---

## Page 22

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
21
3GPP TR 38.901 version 14.3.0 Release 14
 
Figure 7.2-1: Layout of indoor office scenarios. 
 
RMa 
The rural deployment scenario focuses on larger and continuous coverage. The key characteristics of this scenario are 
continuous wide area coverage supporting high speed vehicles. This scenario will be noise-limited and/or interference-
limited, using macro TRPs. Details of RMa scenario is described in Table 7.2-3. 
Table 7.2-3: Evaluation parameters for RMa  
Parameters 
RMa 
Carrier Frequency  
Up to 7Ghz 
BS height 
BS
h
 
35m 
Layout 
Hexagonal grid, 19 Macro sites, 3sectors per site, ISD = 1732m or 5000m 
UT height 
UT
h
 
1.5m 
UT distribution 
Uniform 
Indoor/Outdoor 
50% indoor and 50% in car 
LOS/NLOS 
LOS and NLOS 
Min BS - UT 
distance(2D) 
35m 
 
7.3 
Antenna modelling 
This subclause captures the antenna array structures considered in this SI for calibration. 
The BS antenna is modelled by a uniform rectangular panel array, comprising MgNg panels, as illustrated in Figure 7.3-1 
with Mg being the number of panels in a column and Ng being the number of panels in a row. Furthermore the following 
properties apply: 
- 
Antenna panels are uniformly spaced in the horizontal direction with a spacing of dg,H and in the vertical 
direction with a spacing of dg,V. 
- 
On each antenna panel, antenna elements are placed in the vertical and horizontal direction, where N is the 
number of columns, M is the number of antenna elements with the same polarization in each column.  
- 
Antenna numbering on the panel illustrated in Figure 7.3-1 assumes observation of the antenna array from 
the front (with x-axis pointing towards broad-side and increasing y-coordinate for increasing column 
number).  


---

## Page 25

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
24
3GPP TR 38.901 version 14.3.0 Release 14
7.4 
Pathloss, LOS probability and penetration modelling 
7.4.1 
Pathloss 
The pathloss models are summarized in Table 7.4.1-1 and the distance definitions are indicated in Figure 7.4.1-1 and 
Figure 7.4.1-2. Note that the distribution of the shadow fading is log-normal, and its standard deviation for each 
scenario is given in Table 7.4.1-1. 
 
 
d3D-out
d3D-in
 
Figure7.4.1-1: Definition of d2D and d3D  
for outdoor UTs 
Figure 7.4.1-2: Definition of d2D-out, d2D-in  
and d3D-out, d3D-in for indoor UTs.  
Note that  
 
(
)
(
)
2
UT
BS
2
in
2D
out
2D
in
3D
out
3D
h
h
d
d
d
d
−
+
+
=
+
−
−
−
−
 
(7.4-1) 


---

## Page 27

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
26
3GPP TR 38.901 version 14.3.0 Release 14
Scenario 
LOS/NLOS 
Pathloss [dB], fc is in GHz and d is in meters, see note 6 
Shadow  
fading  
std [dB] 
Applicability range,  
antenna height  
default values  
RMa 
LOS 
⎩
⎨
⎧
≤
≤
≤
≤
=
−
km
10
m
10
2D
BP
2
BP
2D
1
LOS
RMa
d
d
PL
d
d
PL
PL
, see note 5 
 
3D
10
72
.1
3D
10
72
.1
3D
10
1
)
(
log
002
.0
)
77
.
14
,
044
.0
min(
         
)
(
log
)
10
,
03
.0
min(
)3
/
40
(
log
20
d
h
h
d
h
f
d
PL
c
+
−
+
=
π
 
)
/
(
log
40
)
(
BP
3D
10
BP
1
2
d
d
d
PL
PL
+
=
 
 
 
 
 
4
SF =
σ
 
 
6
SF =
σ
 
35m
BS =
h
 
m
5.1
UT =
h
 
m
20
=
W
 
m
5
=
h
 
h = avg. building height 
W = avg. street width 
The applicability ranges:  
m
50
m
5
≤
≤h
 
m
50
m
5
≤
≤W
 
m
150
0m
1
BS ≤
≤h
 
m
10
m
1
UT ≤
≤h
 
NLOS 
)
,
max(
NLOS
RMa
LOS
RMa
NLOS
RMa
−
−
−
′
=
L
P
PL
PL
 
for 
km
5
m
10
2D ≤
≤d
 
)
97
4
))
75
11
(
(log
2
3
(
)
(
log
20
        
)
3
)
(
))(log
(
log
1
3
42
43
(
        
)
(
log
)
)
/
(
7
3
37
24
(
        
)
(
log
5
7
)
(
log
1
7
04
161
2
UT
10
10
3D
10
BS
10
BS
10
2
BS
10
10
NLOS
RMa
.
h
.
.
f
d
h
.
.
h
h
h
.
.
h
.
+
W
.
.
L
P
c
−
−
+
−
−
+
−
−
−
=
′
−
 
 
 
8
SF =
σ
 
UMa 
LOS 
⎩
⎨
⎧
≤
≤
′
′
≤
≤
=
−
km
5
m
10
2D
BP
2
BP
2D
1
LOS
UMa
d
d
PL
d
d
PL
PL
, see note 1 
 
)
(
log
20
)
(
log
22
0.
28
10
3D
10
1
cf
d
PL
+
+
=
 
)
)
(
)
((
log
9
       
          
)
(
log
20
)
(
log
40
0.
28
2
UT
BS
2
BP
10
10
3D
10
2
h
h
d
f
d
PL
c
−
+
′
−
+
+
=
 
 
 
 
 
4
SF =
σ
 
m
5.
22
m
5.1
UT ≤
≤h
 
25m
BS =
h
 
NLOS 
)
,
max(
NLOS
UMa
LOS
UMa
NLOS
UMa
−
−
−
′
=
L
P
PL
PL
 
for 
km
5
m
10
2D ≤
≤d
 
 
(
)
(
)
)
5.1
(
6.0
log
20
log
08
.
39
54
.
13
UT
10
3D
10
NLOS
UMa
−
−
+
+
=
′
−
h
f
d
L
P
c
 
 
 
6
SF =
σ
 
m
5.
22
m
5.1
UT ≤
≤h
 
25m
BS =
h
 
Explanations: see note 
3 
Optional 
(
)
(
)
3D
10
10
log
30
log
20
4.
32
PL
d
fc +
+
=
 
8.7
SF =
σ
 
 
UMi - Street Canyon 
LOS 
⎩
⎨
⎧
≤
≤
′
′
≤
≤
=
−
km
5
m
10
2D
BP
2
BP
2D
1
LOS
UMi
d
d
PL
d
d
PL
PL
, see note 1 
 
)
(
log
20
)
(
log
21
4.
32
10
3D
10
1
cf
d
PL
+
+
=
 
)
)
(
)
((
log
5.9
       
          
)
(
log
20
)
(
log
40
4.
32
2
UT
BS
2
BP
10
10
3D
10
2
h
h
d
f
d
PL
c
−
+
′
−
+
+
=
 
4
SF =
σ
 
m
5.
22
m
5.1
UT ≤
≤h
 
m
0
1
BS =
h
 


---

## Page 28

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
27
3GPP TR 38.901 version 14.3.0 Release 14
NLOS 
)
,
max(
NLOS
UMi
LOS
UMi
NLOS
UMi
−
−
−
′
=
L
P
PL
PL
 
for 
km
5
m
10
2D ≤
≤d
 
 
(
)
(
)
)
5.1
(
3.0
log
3.
21
4.
22
log
3.
35
UT
10
3D
10
NLOS
UMi
−
−
+
+
=
′
−
h
f
d
L
P
c
 
82
.7
SF =
σ
 
m
5.
22
m
5.1
UT ≤
≤h
 
m
0
1
BS =
h
 
Explanations: see note 
4 
Optional 
(
)
(
)
3D
10
10
log
9.
31
log
20
4.
32
PL
d
fc +
+
=
 
2.8
SF =
σ
 
 
InH - Office 
LOS 
)
(
log
20
)
(
log
3.
17
4.
32
10
3D
10
LOS
InH
cf
d
PL
+
+
=
−
 
3
SF =
σ
 
m
150
m
1
3D ≤
≤d
 
NLOS 
)
,
max(
NLOS
InH
LOS
InH
NLOS
InH
−
−
−
′
=
L
P
PL
PL
 
(
)
(
)
cf
d
L
P
10
3D
10
NLOS
InH
log
9.
24
30
.
17
log
3.
38
+
+
=
′
−
 
03
.8
SF =
σ
 
m
150
m
1
3D ≤
≤d
 
Optional 
(
)
(
)
3D
10
10
NLOS
-
InH
log
9.
31
log
20
4.
32
d
f
L
P
c +
+
=
′
 
29
.8
SF =
σ
 
m
150
m
1
3D ≤
≤d
 
Note 1: 
Breakpoint distance d'BP = 4 h'BS h'UT fc/c, where fc is the centre frequency in Hz, c = 3.0×108 m/s is the 
propagation velocity in free space, and h'BS and h'UT are the effective antenna heights at the BS and the UT, 
respectively. The effective antenna heights h'BS and h'UT are computed as follows: h'BS = hBS – hE, h'UT = hUT – hE, 
where hBS and hUT are the actual antenna heights, and hE is the effective environment height. For UMi hE = 1.0m. 
For UMa hE=1m with a probability equal to 1/(1+C(d2D, hUT)) and chosen from a discrete uniform distribution 
uniform(12,15,…,(hUT-1.5)) otherwise. With C(d2D, hUT) given by 
 
(
)
(
)
⎪⎩
⎪⎨
⎧
≤
≤
⎟
⎠
⎞
⎜
⎝
⎛
−
<
=
m
23
m
13
,
10
13
m
13
,
0
,
UT
2D
5.1
UT
UT
UT
2D
h
d
g
h
h
h
d
C
, 
 
where 
 
(
)
⎪⎩
⎪⎨
⎧
<
⎟
⎠
⎞
⎜
⎝
⎛−
⎟
⎠
⎞
⎜
⎝
⎛
≤
=
2D
2D
3
2D
2D
2D
m
18
,
150
exp
100
4
5
m
18
,
0
d
d
d
d
d
g
.  
 
Note that hE depends on d2D and hUT and thus needs to be independently determined for every link between BS 
sites and UTs. A BS site may be a single BS or multiple co-located BSs. 
Note 2: 
The applicable frequency range of the PL formula in this table is 0.5 < fc < fH GHz, where fH = 30 GHz for RMa 
and fH = 100 GHz for all the other scenarios. It is noted that RMa pathloss model for >7 GHz is validated based 
on a single measurement campaign conducted at 24 GHz. 
Note 3: 
UMa NLOS pathloss is from TR36.873 with simplified format and PLUMa-LOS = Pathloss of UMa LOS outdoor 
scenario. 
Note 4: 
PLUMi-LOS = Pathloss of UMi-Street Canyon LOS outdoor scenario. 
Note 5: 
Break point distance dBP = 2π hBS hUT fc/c, where fc is the centre frequency in Hz, c = 3.0 × 108 m/s is the 
propagation velocity in free space, and hBS and hUT are the antenna heights at the BS and the UT, respectively. 
Note 6: 
fc denotes the center frequency normalized by 1GHz, all distance related values are normalized by 1m, unless it 
is stated otherwise. 
 


---

## Page 29

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
28
3GPP TR 38.901 version 14.3.0 Release 14
7.4.2 
LOS probability 
The Line-Of-Sight (LOS) probabilities are given in Table 7.4.2-1. 
Table 7.4.2-1 LOS probability 
Scenario 
LOS probability (distance is in meters) 
RMa 
⎪⎩
⎪⎨
⎧
<
⎟
⎠
⎞
⎜
⎝
⎛
−
−
≤
=
out
-
2D
out
-
2D
out
-
2D
LOS
m
10
,
1000
10
exp
m
10
,
1
Pr
d
d
d
 
UMi - Street 
canyon 
⎪⎩
⎪⎨
⎧
<
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛−
⎟
⎠
⎞
⎜
⎝
⎛−
+
≤
=
out
-
2D
out
-
2D
out
-
2D
out
-
2D
out
-
2D
LOS
m
18
,
18
1
36
exp
18
m
18
,
1
Pr
d
d
d
d
d
 
UMa 
(
)
⎪⎩
⎪⎨
⎧
<
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
⎟
⎠
⎞
⎜
⎝
⎛−
⎟
⎠
⎞
⎜
⎝
⎛
′
+
⎥⎥
⎦
⎤
⎢⎢
⎣
⎡
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛−
⎟
⎠
⎞
⎜
⎝
⎛−
+
≤
=
out
-
2D
out
-
2D
3
out
-
2D
UT
out
-
2D
out
-
2D
out
-
2D
out
-
2D
LOS
m
18
,
150
exp
100
4
5
1
18
1
63
exp
18
m
18
,
1
Pr
d
d
d
h
C
d
d
d
d
where 
⎪⎩
⎪⎨
⎧
≤
<
⎟
⎠
⎞
⎜
⎝
⎛
−
≤
=
′
m
23
m
13
,
10
13
m
13
,
0
)
(
UT
5.1
UT
UT
UT
h
h
h
h
C
 
 
Indoor - Mixed 
office 
⎪
⎪
⎪
⎩
⎪
⎪
⎪
⎨
⎧
≤
⋅
⎟
⎠
⎞
⎜
⎝
⎛
−
−
<
<
⎟
⎠
⎞
⎜
⎝
⎛
−
−
≤
=
in
-
2D
in
-
2D
in
-
2D
in
-
2D
in
-
2D
LOS
m
5.6,
32
.0
6.
32
5.6
exp
m
5.6
.2m
1,
7.4
2.1
exp
m
2.1
,
1
Pr
d
d
d
d
d
 
Indoor - Open 
office 
⎪
⎪
⎪
⎩
⎪
⎪
⎪
⎨
⎧
<
⋅⎟
⎠
⎞
⎜
⎝
⎛
−
−
≤
<
⎟
⎠
⎞
⎜
⎝
⎛
−
−
≤
=
in
-
2D
in
-
2D
in
-
2D
in
-
2D
in
-
2D
LOS
m
49
,
54
.0
7.
211
49
exp
m
49
m
5,
8.
70
5
exp
m
5
,
1
Pr
d
d
d
d
d
 
Note: 
The LOS probability is derived with assuming antenna heights of 3m for indoor, 10m for UMi, and 25m 
for UMa 
 
7.4.3 
O2I penetration loss 
7.4.3.1 
O2I building penetration loss 
The pathloss incorporating O2I building penetration loss is modelled as in the following: 
 
(
)
2
in
tw
b
,0
PL
PL
PL
PL
P
N
σ
+
+
+
=
 
(7.4-2) 
where 
b
PL  is the basic outdoor path loss given in Subclause 7.4.1, where 
3D
d
 is replaced by 
in
3D
out
3D
−
−
+ d
d
 . 
tw
PL
 is the building penetration loss through the external wall, 
in
PL  is the inside loss dependent on the depth into the 
building, and σP is the standard deviation for the penetration loss.  


---

## Page 33

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
32
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.5-1: Notations in the global coordinate system (GCS)  
Parameter 
Notation 
LOS AOD 
ϕLOS,AOD 
LOS AOA 
ϕLOS,AOA 
LOS ZOD 
θLOS,ZOD 
LOS ZOA 
θLOS,ZOA 
AOA for cluster n 
ϕn,AOA 
AOD for cluster n 
ϕn,AOD 
AOA for ray m in cluster n 
ϕn,m,AOA 
AOD for ray m in cluster n 
ϕn,m,AOD 
ZOA for cluster n 
θn,ZOA 
ZOD for cluster n 
θn,ZOD 
ZOA for ray m in cluster n 
θn,m,ZOA 
ZOD for ray m in cluster n 
θn,m,ZOD 
Receive antenna element u field pattern in the direction of the spherical basis vector θˆ  
Frx,u,θ 
Receive antenna element u field pattern in the direction of the spherical basis vector φˆ
 
Frx,u,ϕ 
Transmit antenna element s field pattern in the direction of the spherical basis vector θˆ  
Ftx,s,θ 
Transmit antenna element s field pattern in the direction of the spherical basis vector φˆ
 
Frx,s,ϕ 
 
Step 1: Set environment, network layout, and antenna array parameters 
a) Choose one of the scenarios (e.g. UMa, UMi-Street Canyon, RMa or InH-Office). Choose a global coordinate 
system and define zenith angle θ, azimuth angle ϕ, and spherical basis vectors θˆ , φˆ as shown in Figure 7.3-2. 
Note: Scenario RMa is for up to 7GHz while others are for up to 100GHz 
b) Give number of BS and UT 
c) Give 3D locations of BS and UT, and determine LOS AOD (ϕLOS,AOD), LOS ZOD (θLOS,ZOD), LOS AOA 
(ϕLOS,AOA), and LOS ZOA (θLOS,ZOA) of each BS and UT in the global coordinate system 
d) Give BS and UT antenna field patterns Frx and Ftx in the global coordinate system and array geometries 
e) Give BS and UT array orientations with respect to the global coordinate system. BS array orientation is defined 
by three angles ΩBS,α (BS bearing angle), ΩBS,β (BS downtilt angle) and ΩBS,γ (BS slant angle). UT array 
orientation is defined by three angles ΩUT,α (UT bearing angle), ΩUT,β (UT downtilt angle) and ΩUT,γ (UT slant 
angle). 
f) Give speed and direction of motion of UT in the global coordinate system 
g) Specify system centre frequency 
cf  and bandwidth B  
Note: 
In case wrapping is used, each wrapping copy of a BS or site should be treated as a separate BS/site 
considering channel generation. 
 
Large scale parameters: 
Step 2: Assign propagation condition (LOS/NLOS) according to Table 7.4.2-1. The propagation conditions for different 
BS-UT links are uncorrelated.  
Also, assign an indoor/outdoor state for each UT. It is noted that all the links from a UT have the same indoor/outdoor 
state.  
Step 3: Calculate pathloss with formulas in Table 7.4.1-1 for each BS-UT link to be modelled. 
Step 4: Generate large scale parameters, e.g. delay spread (DS), angular spreads (ASA, ASD, ZSA, ZSD), Ricean K 
factor (K) and shadow fading (SF) taking into account cross correlation according to Table 7.5-6 and using the 
procedure described in subclause 3.3.1 of [14] with the square root matrix
)
0
(
MxM
C
being generated using the 


---

## Page 35

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
34
3GPP TR 38.901 version 14.3.0 Release 14
 
1
,1
+
=
R
R
LOS
K
K
P
 
(7.5-7) 
and the cluster powers are not normalized as in equation (7.5-6) , but: 
 
(
)
LOS
N
n
n
n
R
n
P
n
P
P
K
P
,1
1
1
1
1
−
δ
+
′
′
+
=
∑=
 
(7.5-8) 
where δ(.) is Dirac's delta function and KR is the Ricean K-factor as generated in Step 4 converted to linear scale. These 
power values are used only in equations (7.5-9) and (7.5-14), but not in equation (7.5-22). 
Assign the power of each ray within a cluster as Pn / M, where M is the number of rays per cluster. 
Remove clusters with less than -25 dB power compared to the maximum cluster power. The scaling factors need not be 
changed after cluster elimination. 
 
Step 7: Generate arrival angles and departure angles for both azimuth and elevation. 
The composite PAS in azimuth of all clusters is modelled as wrapped Gaussian. The AOAs are determined by applying 
the inverse Gaussian function (7.5-9) with input parameters Pn and RMS angle spread ASA  
 
(
)
(
)
φ
φ
C
P
P
n
n
AOA
n
max
ln
)
4.1
/
ASA
(
2
,
−
=
′
, 
(7.5-9) 
with 
φ
C  defined as 
 
(
)
⎪⎩
⎪⎨
⎧
+
−
−
⋅
=
NLOS
for 
,
LOS
for 
,
0001
.0
002
.0
028
.0
1035
.1
NLOS
3
2
NLOS
φ
φ
φ
C
K
K
K
C
C
, 
(7.5-10) 
where 
NLOS
φ
C
 is defined as a scaling factor related to the total number of clusters and is given in Table 7.5-2: 
Table 7.5-2: Scaling factors for AOA, AOD generation 
# clusters 
4 
5 
8 
10 
11 
12 
14 
15 
16 
19 
20 
NLOS
φ
C
 
0.779 
0.860 
1.018 
1.090 
1.123 
1.146 
1.190 
1.211 
1.226 
1.273 
1.289 
 
In the LOS case, constant 
φ
C  also depends on the Ricean K-factor K in [dB], as generated in Step 4. Additional scaling 
of the angles is required to compensate for the effect of LOS peak addition to the angle spread. 
 
Assign positive or negative sign to the angles by multiplying with a random variable Xn with uniform distribution to the 
discrete set of {1,–1}, and add component 
(
)
(
)
2
7
ASA
,0
~ N
Yn
 to introduce random variation 
 
AOA
LOS
n
AOA
n
n
AOA
n
Y
X
,
,
,
φ
φ
φ
+
+
′
=
, 
(7.5-11) 
where ϕLOS,AOA is the LOS direction defined in the network layout description, see Step1c. 
In the LOS case, substitute (7.5-11) by (7.5-12) to enforce the first cluster to the LOS direction ϕLOS, AOA  
 
(
) (
)
AOA
LOS
AOA
n
AOA
n
n
AOA
n
Y
X
Y
X
,
1
,1
1
,
,
φ
φ
φ
φ
−
+
′
−
+
′
=
 
(7.5-12) 


---

## Page 36

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
35
3GPP TR 38.901 version 14.3.0 Release 14
Finally add offset angles αm from Table 7.5-3 to the cluster angles 
 
m
ASA
AOA
n
AOA
m
n
c
α
φ
φ
+
=
,
,
,
, 
(7.5-13) 
where cASA is the cluster-wise rms azimuth spread of arrival angles (cluster ASA) in Table 7.5-6. 
Table 7.5-3: Ray offset angles within a cluster, given for rms angle spread normalized to 1 
Ray number m 
Basis vector of offset angles αm 
1,2 
± 0.0447 
3,4 
± 0.1413 
5,6 
± 0.2492 
7,8 
± 0.3715 
9,10 
± 0.5129 
11,12 
± 0.6797 
13,14 
± 0.8844 
15,16 
± 1.1481 
17,18 
± 1.5195 
19,20 
± 2.1551 
 
The generation of AOD (
AOD
m
n
,
,
φ
) follows a procedure similar to AOA as described above. 
The generation of ZOA assumes that the composite PAS in the zenith dimension of all clusters is Laplacian (see Table 
7.5-6). The ZOAs are determined by applying the inverse Laplacian function (7.5-14) with input parameters Pn and 
RMS angle spread ZSA 
 
(
)
(
)
θ
θ
C
P
P
n
n
ZOA
n
max
ln
ZSA
,
−
=
′
, 
(7.5-14) 
 with 
θ
C  defined as 
 
(
)
⎩
⎨
⎧
+
−
+
⋅
=
NLOS
for 
 ,
LOS
for 
 ,
0002
.0
0077
.0
0.0339
1.3086
NLOS
3
2
NLOS
θ
θ
θ
C
K
K
K
C
C
, (7.5-15) 
Where 
NLOS
θ
C
 is a scaling factor related to the total number of clusters and is given in Table 7.5-4: 
Table 7.5-4: Scaling factors for ZOA, ZOD generation 
# clusters 
8 
10 
11 
12 
15 
19 
20 
NLOS
θ
C
 
0.889 
0.957 
1.031 
1.104 
1.1088 
1.184 
1.178 
 
In the LOS case, constant 
θ
C  also depends on the Ricean K-factor K in [dB], as generated in Step 4. Additional scaling 
of the angles is required to compensate for the effect of LOS peak addition to the angle spread.  
Assign positive or negative sign to the angles by multiplying with a random variable Xn with uniform distribution to the 
discrete set of {1,–1}, and add component 
(
)
(
)
2
7
ZSA
,0
~ N
Yn
 to introduce random variation 
 
ZOA
n
ZOA
n
n
ZOA
n
Y
X
θ
θ
θ
+
+
′
=
,
,
, 
(7.5-16) 
where 
°
= 90
ZOA
θ
 if the BS-UT link is O2I and 
ZOA
LOS
ZOA
,
θ
θ
=
otherwise. The LOS direction is defined in the 
network layout description, see Step1c. 
In the LOS case, substitute (7.5-16) by (7.5-17) to enforce the first cluster to the LOS direction θLOS,ZOA  
 
(
) (
)
ZOA
LOS
ZOA
n
ZOA
n
n
ZOA
n
Y
X
Y
X
,
1
,1
1
,
,
θ
θ
θ
θ
−
+
′
−
+
′
=
. 
(7.5-17) 


---

## Page 38

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
37
3GPP TR 38.901 version 14.3.0 Release 14
The method described below is used at least for drop-based evaluations irrespective of UT speeds. Relevant cases for 
drop-based evaluations are: 
- 
Case 1: For low complexity evaluations 
- 
Case 2: To compare with earlier simulation results,  
- 
Case 3: When none of the additional modelling components are turned on. 
- 
Case 4: When spatial consistency and/or blockage is modeled for MU-MIMO simulations 
- 
Other cases are not precluded 
For the N – 2 weakest clusters, say n = 3, 4,…, N, the channel coefficients are given by: 
 
(7.5-22) 
where Frx,u,θ and Frx,u,ϕ are the field patterns of receive antenna element u according to (7.1-11) and in the direction of 
the spherical basis vectors, 
 and 
 respectively, Ftx,s,θ and Ftx,s,ϕ are the field patterns of transmit antenna element s in 
the direction of the spherical basis vectors, 
 and 
 respectively. Note that the patterns are given in the GCS and 
therefore include transformations with respect to antenna orientation as described in Subclause 7.1. 
 is the 
spherical unit vector with azimuth arrival angle ϕn,m,AOA and elevation arrival angle θn,m,ZOA, given by  
 
, 
(7.5-23) 
where n denotes a cluster and m denotes a ray within cluster n. 
 is the spherical unit vector with azimuth departure 
angle ϕn,m,AOD and elevation departure angle θn,m,ZOD, given by 
 
, 
(7.5-24) 
where n denotes a cluster and m denotes a ray within cluster n. Also, 
is the location vector of receive antenna 
element u and 
is the location vector of transmit antenna element s, κn,m is the cross polarisation power ratio in 
linear scale, and λ0 is the wavelength of the carrier frequency. If polarisation is not considered, the 2x2 polarisation 
matrix can be replaced by the scalar 
 and only vertically polarised field patterns are applied. 
The Doppler frequency component depends on the arrival angles (AOA, ZOA), and the UT velocity vector 
with 
speed v, travel azimuth angle ϕv, elevation angle θv and is given by  
 
[
] .
cos
sin
sin
cos
sin
.
where
,
.
ˆ
0
,
,
,
T
v
v
v
v
v
T
m
n
rx
m
n
v
v
v
r
v
θ
φ
θ
φ
θ
λ
=
=
 
(7.5-25) 
For the two strongest clusters, say n = 1 and 2, rays are spread in delay to three sub-clusters (per cluster), with fixed 
delay offset. The delays of the sub-clusters are 
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎥
⎦
⎤
⎢
⎣
⎡
⎥
⎥
⎦
⎤
⎢
⎢
⎣
⎡
Φ
Φ
Φ
Φ
⎥
⎦
⎤
⎢
⎣
⎡
=
−
−
=∑
t
v
r
j
d
r
j
d
r
j
F
F
j
j
j
j
F
F
M
P
t
H
T
m
n
rx
s
tx
T
m
n
tx
u
rx
T
m
n
rx
AOD
m
n
ZOD
m
n
s
tx
AOD
m
n
ZOD
m
n
s
tx
m
n
m
n
m
n
m
n
m
n
m
n
T
M
m
AOA
m
n
ZOA
m
n
u
rx
AOA
m
n
ZOA
m
n
u
rx
n
n
s
u
0
,
,
0
,
,
,
0
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
1
,
,
1
,
,
1
,
,
,
,
,
,
,
,
,
,
,
,
NLOS
,
,
.
ˆ
2
exp
.
ˆ
2
exp
.
ˆ
2
exp
,
,
exp
exp
exp
exp
,
,
)
(
λ
π
λ
π
λ
π
φ
θ
φ
θ
κ
κ
φ
θ
φ
θ
φ
θ
φφ
φθ
θφ
θθ
φ
θ
θˆ
φˆ
θˆ
φˆ
m
n
rxr
,
,
ˆ
⎥
⎥
⎥
⎦
⎤
⎢
⎢
⎢
⎣
⎡
=
ZOA
m
n
AOA
m
n
ZOA
m
n
AOA
m
n
ZOA
m
n
m
n
rx
r
,
,
,
,
,
,
,
,
,
,
,
,
cos
sin
sin
cos
sin
ˆ
θ
φ
θ
φ
θ
m
n
txr
,
,ˆ
⎥
⎥
⎥
⎦
⎤
⎢
⎢
⎢
⎣
⎡
=
ZOD
m
n
AOD
m
n
ZOD
m
n
AOD
m
n
ZOD
m
n
m
n
txr
,
,
,
,
,
,
,
,
,
,
,
,
cos
sin
sin
cos
sin
ˆ
θ
φ
θ
φ
θ
u
rx
d
,
s
tx
d
,
(
)
m
n
j
,
exp Φ
v


---

## Page 39

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
38
3GPP TR 38.901 version 14.3.0 Release 14
 
 
(7.5-26) 
where 
 is cluster delay spread specified in Table 7.5-6. When intra-cluster delay spread is unspecified (i.e., N/A) 
the value 3.91 ns is used; it is noted that this value results in the legacy behaviour with 5 and 10 ns sub-cluster delays. 
Twenty rays of a cluster are mapped to sub-clusters as presented in Table 7.5-5 below. The corresponding offset angles 
are taken from Table 7.5-3 with mapping of Table 7.5-5. 
Table 7.5-5: Sub-cluster information for intra cluster delay spread clusters 
sub-cluster # 
 
mapping to rays 
 
Power 
 
delay offset 
 
 
 
10/20 
0 
 
 
6/20 
1.28 
 
 
 
4/20 
2.56 
 
 
Then, the channel impulse response is given by: 
 
 
(7.5-27) 
where 
 is given in (7.5-22) and 
 defined as: 
 
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎥
⎦
⎤
⎢
⎣
⎡
⎥
⎥
⎦
⎤
⎢
⎢
⎣
⎡
Φ
Φ
Φ
Φ
⎥
⎦
⎤
⎢
⎣
⎡
=
−
−
t
v
r
j
d
r
j
d
r
j
F
F
j
j
j
j
F
F
M
P
t
H
T
m
n
rx
s
tx
T
m
n
tx
u
rx
T
m
n
rx
AOD
m
n
ZOD
m
n
s
tx
AOD
m
n
ZOD
m
n
s
tx
m
n
m
n
m
n
m
n
m
n
m
n
T
AOA
m
n
ZOA
m
n
u
rx
AOA
m
n
ZOA
m
n
u
rx
n
m
n
s
u
0
,
,
0
,
,
,
0
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
1
,
,
1
,
,
,
,
,
,
,
,
,
,
,
,
,
,
NLOS
,
,
,
.
ˆ
2
exp
.
ˆ
2
exp
.
ˆ
2
exp
,
,
exp
exp
exp
exp
,
,
)
(
λ
π
λ
π
λ
π
φ
θ
φ
θ
κ
κ
φ
θ
φ
θ
φ
θ
φφ
φθ
θφ
θθ
φ
θ
(7.5-28) 
In the LOS case, determine the LOS channel coefficient by: 
 
(
)
(
)
(
)
(
)
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛−
⋅
⎥
⎦
⎤
⎢
⎣
⎡
⎥⎦
⎤
⎢⎣
⎡
−
⎥
⎦
⎤
⎢
⎣
⎡
=
t
v
r
j
d
r
j
d
r
j
d
j
F
F
F
F
t
H
T
LOS
rx
s
tx
T
LOS
tx
u
rx
T
LOS
rx
AOD
LOS
ZOD
LOS
s
tx
AOD
LOS
ZOD
LOS
s
tx
T
AOA
LOS
ZOA
LOS
u
rx
AOA
LOS
ZOA
LOS
u
rx
s
u
0
,
0
,
,
0
,
,
0
3D
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
LOS
1,
,
.
ˆ
2
exp
.
ˆ
2
exp
.
ˆ
2
exp
2
exp
,
,
1
0
0
1
,
,
)
(
λ
π
λ
π
λ
π
λ
π
φ
θ
φ
θ
φ
θ
φ
θ
φ
θ
φ
θ
(7.5-29) 
where δ(.) is the Dirac's delta function and KR is the Ricean K-factor as generated in Step 4 converted to linear scale. 
Then, the channel impulse response is given by adding the LOS channel coefficient to the NLOS channel impulse 
response and scaling both terms according to the desired K-factor 
 as 
 
. 
(7.5-30) 
Step 12: Apply pathloss and shadowing for the channel coefficients.
DS
n
n
DS
n
n
n
n
c
c
  
2.56
  
1.28
3,
2
,
1,
+
=
+
=
=
τ
τ
τ
τ
τ
τ
DS
c
i
iR
M
Ri
n
i
n
τ
τ
−
,
1
=
i
{
}
20
,
19
,8,7,6,5,4,3,2,1
1 =
R
2
=
i
{
}
18
,
17
,
12
,
11
,
10
,9
2 =
R
DS
c
3
=
i
{
}
16
,
15
,
14
,
13
3 =
R
DS
c
)
(
)
(
)
(
)
(
)
,
(
3
NLOS
,
,
2
1
3
1
,
NLOS
,
,
,
NLOS
,
n
N
n
n
s
u
n
i
R
m
i
n
m
n
s
u
s
u
t
H
t
H
t
H
i
τ
τ
δ
τ
τ
δ
τ
−
+
−
=
∑
∑∑∑
=
=
=
∈
)
(
NLOS
,
,
t
H
n
s
u
)
(
NLOS
,
,
,
t
H
m
n
s
u
R
K
(
)
(
)
1
LOS
1,
,
NLOS
,
LOS
,
)
(
1
,
1
1
)
,
(
τ
τ
δ
τ
τ
−
+
+
+
=
t
H
K
K
t
H
K
t
H
s
u
R
R
s
u
R
s
u


---

## Page 41

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
40
3GPP TR 38.901 version 14.3.0 Release 14
Scenarios 
UMi - Street Canyon
UMa
LOS
NLOS
O2I
LOS
NLOS
O2I
Delay spread (DS) 
lgDS=log10(DS/1s) 
μlgDS 
-0.24 log10(1+ fc) - 7.14 
-0.24 log10(1+ fc) - 6.83 
-6.62 
-6.955 - 0.0963 
log10(fc) 
-6.28 - 0.204 log10(fc) 
-6.62 
σlgDS 
0.38 
0.16 log10(1+ fc) + 0.28 
0.32 
0.66 
0.39 
0.32 
AOD spread (ASD) 
lgASD=log10(ASD/1°) 
μlgASD 
-0.05 log10(1+ fc) + 1.21 
-0.23 log10(1+ fc) + 1.53 
1.25 
1.06 + 0.1114 log10(fc) 
1.5 - 0.1144 log10(fc) 
1.25 
σlgASD 
0.41 
0.11 log10(1+ fc) + 0.33 
0.42 
0.28 
0.28 
0.42 
AOA spread (ASA) 
lgASA=log10(ASA/1°) 
μlgASA 
-0.08 log10(1+ fc) + 1.73 
-0.08 log10(1+ fc) + 1.81 
1.76 
1.81 
2.08 - 0.27 log10(fc) 
1.76 
σlgASA 
0.014 log10(1+ fc) + 0.28 
0.05 log10(1+ fc) + 0.3 
0.16 
0.20 
0.11 
0.16 
ZOA spread (ZSA) 
lgZSA=log10(ZSA/1°) 
μlgZSA 
-0.1 log10(1+ fc) + 0.73 
-0.04 log10(1+ fc) + 0.92 
1.01 
0.95 
-0.3236 log10(fc) + 1.512 
1.01 
σlgZSA 
-0.04 log10(1+ fc) + 0.34 
-0.07 log10(1+ fc) + 0.41 
0.43 
0.16 
0.16 
0.43 
Shadow fading (SF) [dB] 
σSF 
See Table 7.4.1-1 
See Table 7.4.1-1 
7 
See Table 7.4.1-1 
See Table 7.4.1-1 
7 
K-factor (K) [dB] 
μK 
9 
N/A 
N/A 
9 
N/A 
N/A 
σK 
5 
N/A 
N/A 
3.5 
N/A 
N/A 
Cross-Correlations  
ASD vs DS 
0.5  
0  
0.4 
0.4 
0.4 
0.4 
ASA vs DS 
0.8  
0.4  
0.4 
0.8 
0.6 
0.4 
ASA vs SF 
-0.4  
-0.4  
0 
-0.5 
0 
0 
ASD vs SF 
-0.5  
0  
0.2 
-0.5 
-0.6 
0.2 
DS vs SF 
-0.4  
-0.7  
-0.5 
-0.4 
-0.4 
-0.5 
ASD vs ASA 
0.4  
0  
0 
0 
0.4 
0 
ASD vs Κ 
-0.2  
N/A 
N/A 
0 
N/A 
N/A 
ASA vs Κ 
-0.3  
N/A 
N/A 
-0.2 
N/A 
N/A 
DS vs Κ 
-0.7  
N/A 
N/A 
-0.4 
N/A 
N/A 
SF vs Κ 
0.5  
N/A 
N/A 
0 
N/A 
N/A 
Cross-Correlations 1) 
ZSD vs SF 
0  
0  
0 
0 
0 
0 
ZSA vs SF 
0  
0  
0 
-0.8 
-0.4 
0 
ZSD vs K 
0  
N/A 
N/A 
0 
N/A 
N/A 
ZSA vs K 
0  
N/A 
N/A 
0 
N/A 
N/A 
ZSD vs DS 
0  
-0.5  
-0.6 
-0.2 
-0.5 
-0.6 
ZSA vs DS 
0.2  
0  
-0.2 
0 
0 
-0.2 
ZSD vs ASD 
0.5  
0.5  
-0.2 
0.5 
0.5 
-0.2 
ZSA vs ASD 
0.3  
0.5  
0 
0 
-0.1 
0 
ZSD vs ASA 
0  
0  
0 
-0.3 
0 
0 
ZSA vs ASA 
0  
0.2  
0.5 
0.4 
0 
0.5 
ZSD vs ZSA 
0  
0  
0.5 
0 
0 
0.5 
Delay scaling parameter rτ 
3 
2.1 
2.2 
2.5 
2.3 
2.2 
XPR [dB] 
μXPR 
9 
8.0 
9 
8 
7 
9 
σXPR 
3 
3 
5 
4 
3 
5 
Number of clusters N  
12 
19 
12 
12 
20 
12 
Number of rays per cluster M  
20 
20 
20 
20 
20 
20 
Cluster DS (
DS
c
) in [ns] 
5 
11 
11 
max(0.25, 6.5622 
-3.4084 log10(fc)) 
max(0.25, 6.5622 
-3.4084 log10(fc)) 
11 
Cluster ASD (
ASD
c
) in [deg] 
3 
10 
5 
5 
2 
5 


---

## Page 44

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
43
3GPP TR 38.901 version 14.3.0 Release 14
Scenarios 
RMa 
Indoor-Office
LOS
NLOS
O2I
LOS
NLOS
Delay spread (DS) 
lgDS=log10(DS/1s) 
μlgDS 
-7.49 
-7.43 
-7.47 
-0.01 log10(1+fc) - 7.692 
-0.28 log10(1+fc) - 7.173 
σlgDS 
0.55 
0.48 
 0.24 
0.18 
0.10 log10(1+fc) + 0.055 
AOD spread (ASD) 
lgASD=log10(ASD/1°) 
μlgASD 
0.90 
0.95 
0.67 
1.60 
1.62 
σlgASD 
0.38 
0.45 
0.18 
0.18 
0.25 
AOA spread (ASA) 
lgASA=log10(ASA/1°) 
μlgASA 
1.52 
1.52 
1.66 
-0.19 log10(1+fc) + 1.781 
-0.11 log10(1+fc) + 1.863 
σlgASA 
0.24 
0.13 
0.21 
0.12 log10(1+fc) + 0.119 
0.12 log10(1+fc) + 0.059 
ZOA spread (ZSA) 
lgZSA=log10(ZSA/1°) 
μlgZSA 
0.47 
0.58 
0.93 
-0.26 log10(1+fc) + 1.44 
-0.15 log10(1+fc) + 1.387 
σlgZSA 
0.40 
0.37 
0.22 
-0.04 log10(1+fc) + 0.264 
-0.09 log10(1+fc) + 0.746 
Shadow fading (SF) [dB] 
σSF 
See Table 7.4.1-1 
8 
See Table 7.4.1-1 
K-factor (K) [dB] 
μK 
7 
N/A 
N/A 
7 
N/A 
σK 
4 
N/A 
N/A 
4 
N/A 
Cross-Correlations  
ASD vs DS 
0 
-0.4 
0 
0.6 
0.4 
ASA vs DS 
0 
0 
0 
0.8 
0 
ASA vs SF 
0 
0 
0 
–0.5 
–0.4 
ASD vs SF 
0 
0.6 
0 
–0.4 
0 
DS vs SF 
-0.5 
-0.5 
0 
–0.8 
–0.5 
ASD vs ASA 
0 
0 
-0.7 
0.4 
0 
ASD vs Κ 
0 
N/A 
N/A 
0 
N/A 
ASA vs Κ 
0 
N/A 
N/A 
0 
N/A 
DS vs Κ 
0 
N/A 
N/A 
-0.5 
N/A 
SF vs Κ 
0 
N/A 
N/A 
0.5 
N/A 
Cross-Correlations 1) 
ZSD vs SF 
0.01 
-0.04 
0 
0.2 
0 
ZSA vs SF 
-0.17 
-0.25 
0 
0.3 
0 
ZSD vs K 
0 
N/A 
N/A 
0 
N/A 
ZSA vs K 
-0.02 
N/A 
N/A 
0.1 
N/A 
ZSD vs DS 
-0.05 
-0.10 
0 
0.1 
-0.27 
ZSA vs DS 
0.27 
-0.40 
0 
0.2 
-0.06 
ZSD vs ASD 
0.73 
0.42 
0.66 
0.5 
0.35 
ZSA vs ASD 
-0.14 
-0.27 
0.47 
0 
0.23 
ZSD vs ASA 
-0.20 
-0.18 
-0.55 
0 
-0.08 
ZSA vs ASA 
0.24 
0.26 
-0.22 
0.5 
0.43 
ZSD vs ZSA 
-0.07 
-0.27 
0 
0 
0.42 
Delay scaling parameter rτ 
3.8 
1.7 
1.7 
3.6 
3 
XPR [dB] 
μXPR 
12 
7 
7 
11 
10 
σXPR 
4 
3 
3 
4 
4 
Number of clusters N  
11 
10 
10 
15 
19 
Number of rays per cluster M  
20 
20 
20 
20 
20 
Cluster DS (
DS
c
) in [ns] 
N/A 
N/A 
N/A 
N/A 
N/A 
Cluster ASD (
ASD
c
) in [deg] 
2 
2 
2 
5 
5 


---

## Page 46

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
45
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.5-7: ZSD and ZOD offset parameters for UMa 
Scenarios 
LOS 
NLOS 
ZOD spread (ZSD) 
lgZSD=log10(ZSD/1°) 
μlgZSD 
max[-0.5, -2.1(d2D/1000) 
-0.01 (hUT - 1.5)+0.75] 
max[-0.5, -2.1(d2D/1000) 
-0.01(hUT - 1.5)+0.9] 
σlgZSD 
0.40 
0.49 
ZOD offset 
µoffset,ZOD 
0 
e(fc)-10^{a(fc) log10(max(b(fc), d2D)) 
+c(fc) -0.07(hUT-1.5)} 
Note: 
For NLOS ZOD offset:  
a(fc) = 0.208log10(fc)- 0.782;  
b(fc) = 25;  
c(fc) = -0.13log10(fc)+2.03;  
e(fc) = 7.66log10(fc)-5.96. 
 
Table 7.5-8: ZSD and ZOD offset parameters for UMi – Street Canyon 
Scenarios 
LOS 
NLOS 
ZOD spread (ZSD) 
lgZSD=log10(ZSD/1°) 
μlgZSD 
max[-0.21, -14.8(d2D/1000) 
+ 0.01|hUT-hBS| + 0.83] 
max[-0.5, -3.1(d2D/1000) 
+ 0.01 max(hUT-hBS,0) +0.2] 
σlgZSD 
0.35 
0.35 
ZOD offset 
µoffset,ZOD 
0 
-10^{-1.5log10(max(10, d2D))+3.3} 
 
Table 7.5-9: ZSD and ZOD offset parameters for RMa  
Scenarios 
LOS 
NLOS 
O2I 
ZOD spread (ZSD) 
lgZSD=log10(ZSD/1°) 
μlgZSD 
max[-1, -0.17(d2D/1000) 
-0.01(hUT - 1.5) + 0.22] 
max[-1, -0.19(d2D/1000) 
-0.01(hUT - 1.5) + 0.28] 
max[-1, -0.19(d2D/1000) 
-0.01(hUT - 1.5) + 0.28] 
σlgZSD 
0.34 
0.30 
0.30 
ZOD offset 
µoffset,ZOD 
0 
arctan((35 - 3.5)/d2D) 
-arctan((35 - 1.5)/d2D) 
arctan((35 - 3.5)/d2D) 
-arctan((35 - 1.5)/d2D) 
 
Table 7.5-10: ZSD and ZOD offset parameters for Indoor-Office 
Scenarios 
LOS 
NLOS 
ZOD spread (ZSD) 
lgZSD=log10(ZSD/1°) 
μlgZSD 
-1.43 log10(1+ fc)+2.228 
1.08 
σlgZSD 
0.13 log10(1+fc)+0.30 
0.36 
ZOD offset 
µoffset,ZOD 
0 
0 
 
Notes for Table 7.5-7, 7.5-8, 7.5-9, 7.5-10: 
NOTE 1: fc is center frequency in GHz; d2D is BS-UT distance in m. 
NOTE 2: hBS and hUT are antenna heights in m for BS and UT respectively. 
NOTE 3: The following notation for mean (μlgX=mean{log10(X) }) and standard deviation (σlgX=std{log10(X) }) is 
used for logarithmized parameters X. 
NOTE 4: For frequencies below 6 GHz, use fc = 6 when determining the values of the frequency-dependent ZSD 
and ZOD offset parameters in Table 7.5-7 and 7.5-10 
NOTE 5: The ZSD parameters for O2I links are the same parameters that are used for outdoor links, depending on 
the LOS condition of the outdoor link part in Tables 7.5-7 and 7.5-8.  
 
7.6 
Additional modelling components  
The additional modelling components in this subclause are to support advanced simulations, such as simulations with 
very large arrays and large bandwidth, simulations affected by oxygen absorption (frequencies between 53 and 67 
GHz), simulations in which spatial consistency is important (e.g. high number of closely located user), simulations of 


---

## Page 48

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
47
3GPP TR 38.901 version 14.3.0 Release 14
Each ray within a cluster for a given u (Rx) and s (Tx) has unique time of arrival (TOA). The channel coefficient 
generation step (Step 11 in Subclause 7.5) is updated to model individual rays. In this case, the channel response of ray 
m in cluster n for a link between Rx antenna u and Tx antenna s at delay τ  at time t is given by: 
 
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
( )
(
)
( )
(
)
m
n
T
m
n
rx
s
tx
T
m
n
tx
u
rx
T
m
n
rx
AOD
m
n
ZOD
m
n
s
tx
AOD
m
n
ZOD
m
n
s
tx
m
n
m
n
m
n
m
n
m
n
m
n
T
AOA
m
n
ZOA
m
n
u
rx
AOA
m
n
ZOA
m
n
u
rx
m
n
m
n
s
u
t
v
r
j
f
d
r
j
f
d
r
j
F
F
j
j
j
j
F
F
P
t
H
,
0
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
1
,
,
1
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
NLOS
,
,
,
.
ˆ
2
exp
.
ˆ
2
exp
.
ˆ
2
exp
,
,
exp
exp
exp
exp
,
,
)
;
(
τ
τ
δ
λ
π
λ
π
λ
π
φ
θ
φ
θ
κ
κ
φ
θ
φ
θ
τ
φ
θ
φφ
φθ
θφ
θθ
φ
θ
−
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⋅
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎥
⎦
⎤
⎢
⎣
⎡
⎥
⎥
⎦
⎤
⎢
⎢
⎣
⎡
Φ
Φ
Φ
Φ
⎥
⎦
⎤
⎢
⎣
⎡
=
−
−
(7.6-3)  
with ( )
f
λ
 is the wavelength on frequency 
⎥⎦
⎤
⎢⎣
⎡
+
−
∈
2
,
2
B
f
B
f
f
c
c
, which can be implemented by user's own 
method. The delay (TOA) for ray m in cluster n for a link between Rx antenna u and Tx antenna s is given by: 
 
s
tx
T
m
n
tx
c
u
rx
T
m
n
rx
c
m
n
m
n
s
u
d
r
d
r
,
,
,
1
,
,
,
1
,
,
,
,
.
ˆ
.
ˆ
−
−
=τ
τ
 
(7.6-4) 
Note that Equation (7.6-3) only considers the delays 
m
n,
τ
 intentionally. If unequal ray powers are considered, 
m
nP ,  are 
generated according to Subclause 7.6.2.2. Otherwise, ray powers are equal within a cluster, i.e., 
M
P
P
n
m
n
=
,
 for all 
m. Note: this model is developed assuming plane wave propagation.  
7.6.2.2 
Modelling of intra-cluster angular and delay spreads 
With large antenna arrays or large bandwidths, the angle and/or delay resolution can be larger than what the fast fading 
model in Subclause 7.5 is designed to support. To model this effect, the following modifications to Step 7 in Subclause 
7.5 can be optionally used. 
1. The offset angles αm in (7.5-13), (7.5-18) and (7.5-20) are generated independently per cluster and ray using:  
 
{
}
(
)
2,2
unif
~
ZOD
ZOA,
AOD,
AOA,
,
,
−
m
n
α
 
(7.6-5) 
where 
(
)
b
a,
unif
 denotes the continuous uniform distribution in the interval [
]
b
a,
. These random variables may 
further be modelled as spatially consistent with correlation distance equal to the cluster-specific random variable 
correlation distance of Table 7.6.3.1-2. 
2. The relative delay of m-th ray is given by 
{
}
(
)
M
i
i
n
m
n
m
n
1
,
,
,
min
=
′′
−
′′
=
′
τ
τ
τ
, where n is the cluster index, 
(
)
DS
,
2
,0
unif
~
c
m
n
τ ′′
, the cluster DS 
DS
c
 is given in Table 7.5-6. These random variables may further be 
modelled as spatially consistent with correlation distance equal to the cluster-specific random variable 
correlation distance of Table 7.6.3.1-2. In this case, the sub-cluster mapping according to (7.5-26) and Table 7.5-
5 shall not be applied. The delays to be used in Equation (7.6-3) are given by 
m
n
n
m
n
,
,
τ
τ
τ
′
+
=
. 
3. Ray powers are determined unequally by the following process: 
The power of m-th ray in n-th cluster is given by 
∑
=
′
′
⋅
=
M
m
m
n
m
n
n
m
n
P
P
P
P
1
,
,
,
 for m = 1,…,M, where  


---

## Page 50

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
49
3GPP TR 38.901 version 14.3.0 Release 14
- 
Cluster specific offset for AOD/AOA/ZOD/ZOA in Step 7. 
- 
Cluster specific sign for AOD/AOA/ZOD/ZOA in Step 7.  
- 
Optionally in case of large bandwidth as described in Subclause 7.6.2.2 the procedure may apply as well for the 
parameters of rays within a cluster. 
The procedure shall apply to each cluster before sorting the delay. Cluster specific sign for AOD/AOA/ZOD/ZOA in 
Step 7 shall be kept unchanged per simulation drop even if UT position changes during simulation. The ray specific 
random variables include: 
- 
Random coupling of rays in Step 8; 
- 
XPR in Step 9; and 
- 
Random phase in Step 10.  
The random coupling of rays in Step 8 and the intra-cluster delays in Step 11 shall be kept unchanged per simulation 
drop even if UT position changes during simulation. 
Table 7.6.3.1-2 Correlation distance for spatial consistency 
Correlation distance in 
[m] 
RMa 
UMi 
UMa 
Indoor 
LOS 
NLOS 
O2I 
LOS 
NLOS 
O2I 
LOS 
NLOS 
O2I 
Cluster and ray specific 
random variables 
50 
60 
15 
12 
15 
15 
40 
50 
15 
10 
LOS/NLOS state  
60 
50 
50 
10 
Indoor/outdoor state 
50 
50 
50 
N/A 
 
7.6.3.2 
Spatially-consistent UT mobility modelling 
For mobility simulation enhancement, two alternative spatial consistency procedures – Procedure A and Procedure B – 
are described as follows. The procedures presented below consider the downlink direction same as in Subclause 7.5. 
Procedure A: 
For 
0
0 =
t
 when a UT is dropped into the network, spatially consistent powers/delays/angles of clusters are generated 
according to Subclause 7.6.3.1.  
The updated distance of UT should be limited within 1 meter, i.e. when 
1 m
v
t
⋅Δ <
, and the updated procedure in the 
following should take the closest realization instead of 
0
0 =
t
. 
At 
t
t
t
k
k
Δ
+
=
−1
, update channel cluster power/delay/angles based on UT channel cluster power/delay/angles, moving 
speed moving direction and UT position at 
1
−
kt
. 
Cluster delay is updated as:  
 
( )
(
)
(
)
(
)
( )
( )
( )
⎪⎪
⎩
⎪⎪
⎨
⎧
=
+
+
>
Δ
−
=
Δ
−
−
−
0
for 
0
for 
ˆ
~
~
0
3D
0
0
1
1
,
1
k
c
t
d
t
t
k
t
c
t
v
t
r
t
t
n
k
T
k
n
rx
k
n
k
n
τ
τ
τ
τ
 
(7.6-9) 
where  
c  is the speed of light in [m/s]; 


---

## Page 51

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
50
3GPP TR 38.901 version 14.3.0 Release 14
( )
kt
v
 is the UT velocity vector with 
( )
v
t
v
k
=
2
; 
( )
0
3D t
d
 is the 3D distance between Rx antenna and Tx antenna at 0t  in [m]; 
( )
0t
n
τ
 are the cluster delays in [s] as in Step 11 in Subclause 7.5; 
( )
{ }
(
)
⎩
⎨
⎧
′
=
=
Δ
NLOS
for 
min
LOS
for 
0
1
0
N
n
n
t
τ
τ
, where 
n
τ′  are the delays from Equation (7.5-1). 
 
Also, 
 
(
)
(
)
(
)
(
)
(
)
(
)
,ZOA
1
,AOA
1
,
1
,ZOA
1
,AOA
1
,ZOA
1
sin
(
) cos
(
)
ˆ
sin
(
) sin
(
)
cos
(
)
n
k
n
k
rx n
k
n
k
n
k
n
k
t
t
r
t
t
t
t
θ
φ
θ
φ
θ
−
−
−
−
−
−
⎡
⎤
⎢
⎥
= ⎢
⎥
⎢
⎥
⎢
⎥
⎣
⎦
 
(7.6-10) 
where 
ZOA
n,
θ
 and 
AOA
n,
φ
 are cluster specific zenith and azimuth angles of arrival.  
After updating the delays according to equation (7.6-9), the delays over the mobility range are normalized. Equation 
(7.5-2) of the fast fading model is replaced by 
 
( )
( )
( )
{
}
(
)
N
n
k
n
k
n
k
n
t
t
t
1
~
min
~
=
−
=
τ
τ
τ
 
(7.6-10a) 
in which kt  covers the entire duration of the mobility model. 
Cluster powers are updated as in Step 6 using the cluster delays from Equation (7.6-10a). 
Cluster departure angles (
ZOD
,n
θ
 and 
AOD
,n
φ
) and arrival angles (
ZOA
,n
θ
 and 
AOA
,n
φ
) are updated using a cluster-wise 
transformation of the UT velocity vector given by  
 
( )
( )
( )
⎩
⎨
⎧
⋅
=
′
NLOS
for 
LOS
for 
k
n
k
k
n
t
v
R
t
v
t
v
 
(7.6-10b) 
with  
( )
(
)
( )
( )
( )
(
)
k
n
Z
k
n
Y
n
k
n
Y
k
n
Z
n
t
R
t
R
X
t
R
t
R
R
AOA
,
ZOA
,
ZOD
,
AOD
,
2
1
0
0
0
0
0
0
1
2
φ
θ
π
θ
π
π
φ
−
⎟⎠
⎞
⎜⎝
⎛
−
⎥
⎥
⎥
⎦
⎤
⎢
⎢
⎢
⎣
⎡
⎟⎠
⎞
⎜⎝
⎛
−
+
=
, where 
( )
β
Y
R
 and 
( )
α
Z
R
 being the rotation matrices around y-axis and z-axis as defined in Equation (7.1-2). Random 
variable 
{
}
1
,1 −
∈
n
X
 is sampled from a uniform distribution on a NLOS cluster basis and is not changed during the 
UT mobility within a drop. The cluster specific decorrelation distances are 60m, 15m, 50m and 10m for RMa, UMi, 
UMa and Indoor scenarios, respectively. 
Now, the departure and arrival angles in radians are updated as: 
 
( )
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
t
t
t
c
t
t
t
v
t
t
k
n
k
n
k
n
k
n
T
k
n
k
n
k
n
Δ
⋅
′
+
=
−
−
−
−
−
−
1
ZOD
,
1
1
AOD
,
1
ZOD
,
1
1
AOD
,
AOD
,
sin
~
,
ˆ
θ
τ
φ
θ
φ
φ
φ
 
(7.6-11) 
 
( )
(
)
(
)
(
)
(
)
(
)
(
)
t
t
c
t
t
t
v
t
t
k
n
k
n
k
n
T
k
n
k
n
k
n
Δ
⋅
′
+
=
−
−
−
−
−
1
1
AOD
,
1
ZOD
,
1
1
ZOD
,
ZOD
,
~
,
ˆ
τ
φ
θ
θ
θ
θ
 
(7.6-12) 
and 


---

## Page 54

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
53
3GPP TR 38.901 version 14.3.0 Release 14
where 
lgZSD
μ
is the mean of the ZSD log-normal distribution. 
 
Some of the delay and angle spreads and standard deviations used in equations (7.6-15) and (7.6-16) may be frequency-
dependent. In the case of multi-frequency simulations according to Subclause 7.6.5, the largest value among all the 
simulated frequencies should be used in (7.6-15) and (7.6-16) so that the cluster and ray delays and angles (but not the 
powers or the resulting delay or angular spreads) are the same for all frequencies.  
7.6.3.3 
LOS/NLOS, indoor states and O2I parameters 
The LOS state can be determined according to the spatial consistency procedure for random variables as mentioned in 
Subclause 7.6.3.1, by comparing a realization of a random variable generated with distance-dependent LOS probability. 
If the realization is less than the LOS probability, the state is LOS; otherwise NLOS. Decision of LOS and NLOS status 
should be used in Step 2 in Subclause 7.5 if this advanced simulation is performed. 
The same procedure can be applied for determining the indoor state, with the indoor probability instead of the LOS 
probability.  
The correlation distance for LOS state and indoor/outdoor is specified in Table 7.6.3.1-2. 
The indoor distance can be modeled as the minimum of two spatially consistent uniform random variables within (0, 
25) meters with correlation distance 25m. 
Note in case the UT is in an indoor state, the pathloss model changes and a penetration loss is considered. For details on 
the model, see Subclause 7.4.3. Here, the focus is on modelling aspects with respect to spatial consistency. As described 
in Subclause 7.4.3, the penetration loss deviation σp represents variations within and between buildings of the same 
type. For spatial consistency this can be modeled as a spatially consistent random variable with correlation distance 
10m, see Subclause 7.6.3.1. The "building type" is determined using a spatially consistent uniform random variable 
with correlation distance 50 m. The building type is determined by comparing the random variable with P1, where P1 is 
the probability of the building type with low loss penetration. If the realization of the random variable is less than P1, 
the building type is low loss; otherwise the building type is high loss. 
The cluster-specific and ray-specific random variables as defined in Subclause 7.6.3.1 on the same floor are generated 
in the spatial consistency modelling; otherwise, these variables across different floors are uncorrelated. 
In case there is a transition from LOS to NLOS due to UT mobility, there will be a hard transition in the channel 
response. This is because pathloss and LS parameters are different for these states, leading automatically to very 
different channel realizations. To circumvent such hard transitions the optional soft LOS state can be considered to 
determine the PL and the channel impulse responses containing characteristics of both LOS and NLOS. Soft LOS state 
soft
LOS
 is generated by floating numbers between 0 (NLOS) and 1 (LOS) in the spatial consistency modelling. The 
value of 
soft
LOS
is determined by  
 
( )
(
)⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
+
+
=
d
F
G
λ
π
20
arctan
1
2
1
LOSsoft
, 
(7.6-18) 
where:  
- G  is a spatially consistent Gaussian random variable with correlation distance according to Table 7.6.3.1-2;  
- 
( )
( )
(
)1
Pr
2
erf
2
LOS
-1
−
=
d
d
F
; and  
- 
( )
d
LOS
Pr
 is the distance dependent LOS probability function.  
After 
soft
LOS
is obtained, Steps 2-12 of the channel coefficient generation described in Subclause 7.5 are performed 
twice, once with the propagation condition in Step 2 set as LOS and once with the propagation condition in Step 2 set as 
NLOS. The resulting channel coefficients are denoted as 
LOS
H
 and 
NLOS
H
 respectively, where 
LOS
H
 is generated 
with the LOS path loss formula and channel model parameters while is 
NLOS
H
 generated using the NLOS path loss 


---

## Page 55

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
54
3GPP TR 38.901 version 14.3.0 Release 14
formula and channel model parameters. The channel matrix H  with soft LOS state is determined from a linear 
combination of 
LOS
H
 and 
NLOS
H
 as: 
 
(
)
2
soft
NLOS
soft
LOS
soft
LOS
1
LOS
LOS
−
+
=
H
H
H
 
(7.6-19) 
It is noted that soft indoor/outdoor states are not modelled in this TR. Thus the model does not support transitions 
between indoor/outdoor states in mobility simulations.  
7.6.3.4 
Applicability of spatial consistency 
According to the characteristics of different cluster specific parameters and ray specific parameters, the following types 
on spatial consistency are defined: 
- 
Site-specific: parameters for different BS-UT links are uncorrelated, but the parameters for links from co-sited 
sectors to a UT are correlated. 
- 
All-correlated: BS-UT links are correlated. 
In Table 7.6.3.4-1, correlation type for each large scale parameter, cluster specific parameter and ray specific parameter 
is clarified. 
Table 7.6.3.4-1: Correlation type among TRPs 
Parameters 
Correlation type 
Delays 
Site-specific 
Cluster powers 
Site-specific 
AOA/ZOA/AOD/ZOD offset 
Site-specific 
AOA/ZOA/AOD/ZOD sign 
Site-specific 
Random coupling 
Site-specific 
XPR 
Site-specific 
Initial random phase 
Site-specific 
LOS/NLOS states 
Site-specific 
Blockage (Model A) 
All-correlated 
O2I penetration loss 
All-correlated 
Indoor distance 
All-correlated 
Indoor states 
All-correlated 
 
Spatial consistency is not modelled in the following situations: 
- 
Different link types, e.g., outdoor LOS, outdoor NLOS or O2I 
- 
UE locates on different floors 
Table 7.6.3.4-2, lists conditions in which each large scale parameter, cluster specific parameter and ray specific parameter 
is assumed not spatially correlated.  
Table 7.6.3.4-2: Conditions when parameters are not spatially correlated. 
Parameters 
Uncorrelated states 


---

## Page 56

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
55
3GPP TR 38.901 version 14.3.0 Release 14
Delays 
Outdoor LOS/outdoor NLOS/O2I (different floors) 
Cluster powers 
Outdoor LOS/outdoor NLOS/O2I (different floors) 
AOA/ZOA/AOD/ZOD offset 
Outdoor LOS/outdoor NLOS/O2I (different floors) 
AOA/ZOA/AOD/ZOD sign 
Outdoor LOS/outdoor NLOS/O2I (different floors) 
Random coupling 
Outdoor LOS/outdoor NLOS/O2I (different floors) 
XPR 
Outdoor LOS/outdoor NLOS/O2I (different floors) 
Initial random phase 
Outdoor LOS/outdoor NLOS/O2I (different floors) 
Blockage 
Outdoor/O2I (different floors) 
Standard deviation for O2I penetration loss 
Different building types, i.e., high/low loss 
 
7.6.4 
Blockage 
Blockage modelling is an add-on feature to the channel model. The method described in the following applies only 
when this feature is turned on. In addition, the temporal variability of the blockage modelling parameters is on-demand 
basis. It is also noted that the modelling of the blockage does not change LOS/NLOS state of each link. 
When blockage model is applied, the channel generation in Subclause 7.5 should have several additional steps between 
Step 9 and 10 as illustrated in Figure 7.6.4-1. 
 
 
Figure.7.6.4-1 Channel generation procedure with blockage model 
Two alternative models (Model A and Model B) are provided for the blockage modelling. Both approaches have their 
own use cases. Model A is applicable when a generic and computationally efficient blockage modelling is desired. Model 
B is applicable when a specific and more realistic blocking modelling is desired.  


---

## Page 59

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
58
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.6.4.1-4: Spatial correlation distance for different scenarios. 
Spatial correlation 
distance 
corr
d
 in [m] 
for the random 
variable determining 
the centre of the 
blocker 
UMi 
UMa 
RMa 
InH 
LOS 
NLOS 
O2I 
LOS 
NLOS 
O2I 
LOS 
NLOS 
O2I 
LOS 
NLOS 
10 
10 
5 
10 
10 
5 
10 
10 
5 
5 
5 
 
The correlation time is defined by 
v
d
t
corr
corr =
, where v  is the speed of the moving blocker. 
Note: The rectangular blocker description is chosen for self-blocking region with the specific choices of (
sb'
θ
, 
sb'φ
) 
assumed here. Generalization of this description to other choices should be done with care as the rectangular description 
may not be accurate.  
7.6.4.2 
Blockage model B 
Model B adopts a geometric method for capturing e.g., human and vehicular blocking.  
Step a: Determine blockers 
A number, K , of blockers are modelled as rectangular screens that are physically placed on the map. Each screen has 
the dimension by height (
kh ) and width (
k
w ), with the screen centre at coordinate (
)
k
k
k
z
y
x
,
,
.  
Note:  
- 
The number of blockers ( K ), their vertical and horizontal extensions (
kh  and 
k
w ), locations (
)
k
k
k
z
y
x
,
,
, 
density, and movement pattern (if non-stationary) are all simulation assumptions, to allow different blocking 
scenarios to be constructed depending on the need of the particular simulation study. 
 
Recommended parameters for typical blockers are provided in Table 7.6.4.2-5.  
- 
The blocking effect diminishes with increasing distance to the blocker. For implementation purposes it may be 
sufficient to consider only the K  nearest blockers or the blockers closer than some distance from a specific UT.  
Table 7.6.4.2-5: Recommended blocker parameters 
 
Typical set of blockers 
Blocker dimensions 
Mobility pattern 
Indoor; Outdoor 
Human 
Cartesian: w=0.3m; h=1.7m 
Stationary or up to 3 km/h 
Outdoor 
Vehicle 
Cartesian: w=4.8m; h=1.4m 
Stationary or up to 100 km/h 
 
Step b: Determine the blockage attenuation per sub-path 
Attenuation caused by each blocker to each sub-path is modelled using a simple knife edge diffraction model and is given 
by  
 
(
)(
)
(
)
2
1
2
1
1
log
20
10
dB
w
w
h
h
F
F
F
F
L
+
+
−
−
=
 
(7.6-29) 
where 
1h
F , 
2
h
F
 and 
1
w
F
, 
2
w
F
 account for knife edge diffraction at the four edges, and are given by 


---

## Page 60

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
59
3GPP TR 38.901 version 14.3.0 Release 14
 
(
)
(
)
⎪
⎪
⎪
⎩
⎪
⎪
⎪
⎨
⎧
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
−
±
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
−
+
±
=
−
−
paths
other 
 
all
for 
 ,
'
D1
2
tan
LOS
in 
path 
direct 
for 
 ,
2
D
D1
2
tan
2
1
2
1
2
1
2
1
2
1
2
1
2
1
2
1
|
|
|
1
|
|
|
|
|
|
1
|
|
|
π
λ
π
π
π
λ
π
π
r
r
F
w
w
h
h
w
w
h
h
w
w
h
h
w
w
h
h
(7.6-30) 
where λ  is the wave length. As shown in Figure 7.6.4.2-2, 
2
1
2
1
|
|
|
D1
w
w
h
h
 are the projected (onto the side and top view 
planes) distances between the receiver and four edges of the corresponding blocker, and 
2
1
2
1
|
|
|
2
D
w
w
h
h
are the projected 
(onto the side and top view planes) distances between the transmitter and four edges of the corresponding blocker. The 
side view plane is perpendicular to the horizontal ground plane. The top view is perpendicular to the side view. For each 
cluster, the blocker screen is rotated around its centre such that the arrival direction of the corresponding path is always 
perpendicular to the screen. It should be noted that different rotations are required for each individual sub-path. 
Meanwhile, the base and top edges of the screens are always parallel to the horizontal plane. As the screen is perpendicular 
to each sub-path, r  is the distance between the transmitter and receiver for the direct path in LOS, and 'r  is the distance 
between the blocker screen and receiver, projected onto the incoming sub-path direction, for all the other (NLOS) paths. 
In the equation of 
2
1
2
1
|
|
|
w
w
h
h
F
, the plus and minus signs are determined in such a way that, as shown in Figure 7.6.4.2-2,  
- 
if the sub-path (terminated at the receiver or transmitter) does not intersect the screen in side view, minus sign is 
applied for the shortest path among 
1
D1h and 
2
D1h  in the NLOS case (
1
1
D1
D2
h
h
+
and 
2
2
D1
D2
h
h
+
in the 
LOS case) and plus sign is applied for the other edge.  
- 
if the sub-path (terminated at the receiver or transmitter) does not intersect the screen in top view, minus sign is 
applied for the shortest path among 
1
D1w and 
2
D1w  in the NLOS case (
1
1
D1
D2
w
w
+
and 
2
2
D1
D2
w
w
+
for the 
LOS case) and plus sign is applied for the other edge.  
- 
if the sub-path intersects the screen plus signs are applied for both edges. 
For the case of multiple screens the total loss is given by summing the losses of each contributing screen in dB units. 
The model according to option B is consistent in time, frequency and space, and is more appropriate to be used for 
simulations with arbitrarily designated blocker density.  
 
h
r
+
−
+
−
r
r
+
+
+
+
+
+
+
+
h
 
Figure 7.6.4.2-2(a): Illustration of the geometric relation among blocker, receiver and transmitter for 
the LOS path 
 


---

## Page 61

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
60
3GPP TR 38.901 version 14.3.0 Release 14
h
+
−
+
+
+
+
h
'r
'r
'r
 
Figure 7.6.4.2-2(b): Illustration of the geometric relation between blocker and receiver for NLOS paths 
7.6.5 
Correlation modelling for multi-frequency simulations 
This subclause describes how to generate parameters to reflect correlation across different frequencies for a BS-UT link, 
for simulations involved with multiple frequencies.  
For those simulations, the steps in Subclause 7.5 should be revised according to the following: 
- 
The parameters generated in Step 1 are the same for all the frequencies, except for antenna patterns, array 
geometries, system center frequency and bandwidth. 
- 
Propagation conditions generated in Step 2 are the same for all the frequencies. It is noted that soft LOS states 
may be different due to frequency dependent function. 
- 
The parameters generated in Step 4 are the same for all the frequencies, except for possibly frequency-dependent 
scaling of e.g. delay spread and angular spreads according to the LSP tables. I.e. let x be a random variable 
drawn from a Gaussian distribution: x ~ N(0,1). Then the delay spread at frequency f is DS(f)= 10^(μlgDS(f) + 
σlgDS(f)⋅x), where the same value of x is used for all frequencies. A corresponding procedure applies to each of 
the angular spreads. 
- 
The cluster delays and angles resulting from Steps 5-7 are the same for all frequency bands 
- 
Per-cluster shadowing Ζn in Step 6 are independently generated for the frequency bands. 
- 
Cluster powers in Step 6 may be frequency-dependent. 
- 
Steps 8-11 are independently applied for the frequency bands. 
In addition, when blockage is modeled according to Subclause 7.6.4, the positions of blockers are the same across all 
the frequencies. 
Note: 
The requirements above may not be fully aligned with the behavior of the model according to Subclause 
7.5, since cluster delays and angles will be frequency-dependent in scenarios where the DS or AS is 
frequency-dependent. The procedure below may alternatively be used to ensure that cluster delays and 
angles are frequency-independently generated. 
7.6.5.1 Alternative channel generation method 
The alternative method replaces Steps 5-7 in Subclause 7.5 with the below Steps 5'-7'. The inputs to the alternative 
method are the delay and angular spreads determined according to Step 4 at an anchor frequency, e.g. 2 GHz: DS0, 
ASD0, ASA0, ZSD0, ZSA0, the delay and angular spreads determined according to Step 4 at a frequency of interest: DS, 
ASD, ASA, ZSD, ZSA, and the number of clusters N from Table 7.5-6. 
Step 5': Generate nominal delays 
n
τ′  and angles 
n,
AOD
φ′
, 
n
,
AOA
φ′
, 
n
,
ZOD
θ′
, 
n,
ZOA
θ′
. 


---

## Page 63

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
62
3GPP TR 38.901 version 14.3.0 Release 14
or, in the case of LOS, so that 
 
)1
(
1
1
1
1
−
+
+
′
′
+
=
∑=
n
K
K
P
P
K
P
R
R
N
n
n
n
R
n
δ
 
(7.6.30h) 
where 
R
K  is the K-factor converted to linear scale.  
 
Step 7': Generate delays 
n
τ  and angles 
n,
AOD
φ
, 
n,
AOA
φ
, 
n,
ZOD
θ
, 
n,
ZOA
θ
. 
 
⎪⎩
⎪⎨
⎧
′
+
′
=
LOS
for 
,
NLOS
for 
,
2
1
n
R
n
n
K
τ
τ
τ
 
(7.6.30i) 
 
 
⎩
⎨
⎧
+
+
′
+
+
+
′
=
LOS
for 
 ,
NLOS
for 
,
1
ASA
AOA
LOS,
AOA
,
ASA
AOA
LOS,
AOA
,
AOA
,
,
m
n
R
m
n
m
n
c
K
c
α
φ
φ
α
φ
φ
φ
 
(7.6.30j) 
 
 
⎩
⎨
⎧
+
+
′
+
+
+
′
=
LOS
for 
 ,
NLOS
for 
,
1
ASD
AOD
LOS,
AOD
,
ASD
AOD
LOS,
AOD
,
AOD
,
,
m
n
R
m
n
m
n
c
K
c
α
φ
φ
α
φ
φ
φ
 
(7.6.30k) 
 
 
⎩
⎨
⎧
+
+
′
+
+
+
′
=
LOS
for 
 ,
NLOS
for 
,
1
ZSA
ZOA
LOS,
ZOA
,
ZSA
ZOA
LOS,
ZOA
,
ZOA
,
,
m
n
R
m
n
m
n
c
K
c
α
θ
θ
α
θ
θ
θ
 
(7.6.30l) 
 
 
⎩
⎨
⎧
+
+
′
+
+
+
′
=
LOS
for 
 ,
NLOS
for 
,
1
ZSD
ZOD
LOS,
ZOD
,
ZSD
ZOD
LOS,
ZOD
,
ZOD
,
,
m
n
R
m
n
m
n
c
K
c
α
θ
θ
α
θ
θ
θ
 
(7.6.30m) 
 
Repeat Steps 6'-7' for each frequency of interest, reusing the delays and angles from Step 5' for all frequencies. 
Note: The resulting delay and angular spreads of channels generated with this alternative method will be similar but not 
identical to when using Steps 5-7 in Subclause 7.5. 
7.6.6 
Time-varying Doppler shift 
The Doppler shift generally depends on the time evolution of the channel as it is defined as the derivative of the 
channels phase over time. It can be the result from Tx, Rx, or scatterer movement. The more general form of the 
exponential Doppler term as used in Equation (7.5-22) is given by 
 
( )
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
⋅
∫
t
t
T
m
n
rx
t
d
t
v
t
r
j
0
~
~
)
~
(
ˆ
2
exp
0
,
,
λ
π
r
. 
(7.6-31) 


---

## Page 64

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
63
3GPP TR 38.901 version 14.3.0 Release 14
Here, 
)
(
ˆ
,
,
t
r
m
n
rx
 is the normalized vector that points into the direction of the incoming wave as seen from the Rx at time 
t . ( )t
vr
 denotes the velocity vector of the Rx at time t , while 0t  denotes a reference point in time that defines the 
initial phase, e.g. 
0
0 =
t
.  
Note that Equation (7.5-22) only holds for time-invariant Doppler shift, i.e. 
( )
v
r
t
v
t
r
T
m
n
rx
T
m
n
rx
r
r
⋅
=
⋅
,
,
,
,
ˆ
)
(
ˆ
. 
7.6.7 
UT rotation 
UT rotation modelling is an add-on feature. When modelled, Step 1 in Subclause 7.5 shall consider UT rotational 
motion.  
Step 1: 
Add: h) Give rotational motion of UT in terms of its bearing angle, downtilt angle and slant angle. 
7.6.8 
Explicit ground reflection model 
In case the ground reflection shall be modelled explicitly, Equation (7.5-30) has to be replaced by 
 
(
)
(
)
(
)⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
−
+
−
+
+
−
+
=
GR
GR
,
GR
3D
LOS
LOS
1,
,
LOS
NLOS
,
LOS
,
)
(
d
)
(
1
,
1
1
)
,
(
τ
τ
δ
τ
τ
δ
τ
τ
τ
t
H
d
t
H
K
K
t
H
K
t
H
s
u
s
u
R
R
s
u
R
s
u
 
(7.6-32) 
with the delays for the ground reflected and the LOS paths being defined by their lengths, according to the Tx-Rx 
separation 
2D
d
 and the Tx and Rx heights 
tx
h  and 
rx
h  respectively, as 
 
(
)
c
d
h
h
c
d
2
2D
2
rx
tx
GR
GR
+
+
=
=
τ
, 
(7.6-33) 
and 
 
(
)
c
d
h
h
c
d
2
2D
2
rx
tx
3D
LOS
+
−
=
=
τ
. 
(7.6-34) 
The channel coefficient for the ground reflected path is given by 
 
(
)
(
)
(
)
(
)
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛−
⋅
⎥
⎦
⎤
⎢
⎣
⎡
⎥
⎦
⎤
⎢
⎣
⎡
−
⎥
⎦
⎤
⎢
⎣
⎡
=
⊥
t
v
r
j
d
r
j
d
r
j
d
j
F
F
R
R
F
F
t
H
T
s
T
u
T
s
s
T
u
u
s
u
0
GR
rx,
0
,
tx
GR
tx,
0
,
rx
GR
rx,
0
GR
AOD
GR,
ZOD
GR,
,
,
tx
AOD
GR,
ZOD
GR,
,
,
tx
GR
GR
||
AOA
GR,
ZOA
GR,
,
,
rx
AOA
GR,
ZOA
GR,
,
,
rx
GR
,
.
ˆ
2
exp
.
ˆ
2
exp
.
ˆ
2
exp
2
exp
,
,
0
0
,
,
)
(
λ
π
λ
π
λ
π
λ
π
φ
θ
φ
θ
φ
θ
φ
θ
φ
θ
φ
θ
(7.6-35) 
with the normalized vectors pointing towards the ground reflection point from the Tx 
 
(
)
⎥
⎥
⎥
⎦
⎤
⎢
⎢
⎢
⎣
⎡
=
=
ZOD
GR,
AOD
GR,
ZOD
GR,
AOD
GR,
ZOD
GR,
AOD
GR,
ZOD
GR,
GR
tx,
cos
sin
sin
cos
sin
,
ˆ
θ
φ
θ
φ
θ
φ
θ
re
r
 
(7.6-36) 
and from the Rx side 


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

## Page 81

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
80
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.8-5: Simulation assumptions for calibration for spatial consistency 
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
UE distribution 
Following TR36.873, 3D dropping 
uniform dropping for indoor with minimum distance of 0 m 
For Config1: 100% UE indoor and in the 1st floor 
For Config2: 100% UE outdoor 
Mobility 
Config1: UE is stationary 
Config2: UE is moving with random direction and fixed speed, e.g., 30 km/h 
Calibration method 
For Config1: 
Drop multiple UEs in a single cell, determine all permutations of pairs of UEs, collect the 
variables for each pair and bin them into certain distance ranges, e.g., 1m/2m/10m, to get 
enough samples. Collect the following metrics 1) –6). 
For Config2: 
Drop multiple users in the single cell, and collect metric 1)-2) and 7)-9) for each user after 
attachment. 
Metrics 
1) CDF of coupling loss (serving cell) 
2) Wideband SINR before receiver – determined from RSRP (formula) from CRS port 0  
3) Cross-correlation coefficient of delay for the third cluster between paired UEs, see note 
1 
4) Cross-correlation coefficient of AOA for the third cluster between paired UEs 
5) Cross-correlation coefficient of LOS/NLOS status between paired UEs 
6) Cross correlation coefficient of the channel response in Step 11 on the first non-DC 
subcarrier in an OFDM symbol on antenna port 0 received on the first UE antenna over 
multiple realizations between paired UEs 
7) CDF of average varying rate of power for the third cluster, see note 2 
8) CDF of average varying rate of delay for the third cluster (ns) 
9) CDF of average varying rate of AOA for the third cluster (degree) 
NOTE 1 
For the UT pair at a certain distance range, the variables collected by two UEs can be denoted as X and Y, 
respectively, then the cross-correlation coefficient for real number can be written as [E(XY)-E(X)E(Y)] 
/sqrt([E(X^2)-E(X)^2])/ sqrt([E(Y^2)-E(Y)^2]), the cross-correlation coefficient for complex number can be 
written as |[E(XY*)-E(X)E(Y)*]/sqrt([E(XX*)-E(X)E(X)*])/sqrt([E(YY*)-E(Y)E(Y)*])|. 
NOTE 2 
For the average varying rate, we assume the collecting interval, e.g., 100ms, and then get the samples for 
a certain UE, the varying rate can be written as the standard variance of the samples per 100ms.  
 


---

## Page 84

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
83
3GPP TR 38.901 version 14.3.0 Release 14
angle). Give rotational motion of UT in terms of its bearing angle, downtilt angle and slant angle if UT rotation 
is modelled. 
e) Give speed and direction of motion of UT in the global coordinate system for virtual motion.  
f) Give system centre frequency/frequencies and bandwidth(s) for each of BS-UT links 
If the bandwidth (denoted as B ) is greater than c/D Hz, where c is the speed of light and D is the maximum antenna 
aperture in either azimuth or elevation, the whole bandwidth is split into 
B
K  equal-sized frequency bins, where 
⎥⎥
⎤
⎢⎢
⎡
≥
D
c
B
K B
 is a per-implementation parameter taking into account the channel constancy as well as other 
potential evaluation needs, and the bandwidth of each frequency bin is 
B
K
B
B =
Δ
. Within k-th frequency bin, 
the channel power attenuation, phase rotation, Doppler are assumed constant, whose corresponding values are 
calculated based on the centre frequency of k-th frequency bin
B
k
K
f
f
B
c
k
Δ
+
−
−
=
2
1
2
 for 
B
K
k ≤
≤
1
, 
where 
cf  is the centre frequency of the corresponding BS-UT link.  
Step 3: Apply ray-tracing to each pair of link ends (i.e., end-to-end propagation between pair of Tx/Rx arrays).  
a) Perform geometric calculations in ray-tracing to identify propagation interaction types, including LOS, 
reflections, diffractions, penetrations and scattering (in case the digitized map contains random small objects), 
for each propagation path. In general, some maximum orders of different interaction types can be set.  
- 
The theoretical principles and procedures of geometric tracing calculations can be found in [6]~[10][12]. 
This description does not intend to mandate new concepts and/or procedures to the conventional ray-tracing 
algorithms; on the other hand, the implementation-based variations aiming to reduce computation complexity 
are allowed within limits of acceptable calibration tolerances.  
- 
The same geometric calculation is shared among all 
B
K  frequency bins.  
b) Perform electric field calculations over propagation path, based on identified propagation interaction types (LOS, 
reflection, diffraction, penetration and scattering) and centre frequencies of frequency bins.  
 
The details of electric field calculation can be found in [6]~[13]. 
The modelling algorithms in geometry and electric field calculations for different propagation interactions are 
summarized in the table below. 
Table 8.4-1 Principles applied in ray-tracing 
 
Geometry calculation 
Electric field calculation 
LOS 
Free space LOS 
Friis equation [11] 
Reflection 
Snell's law with image-based method [7] 
Fresnel equation [7] 
Diffraction 
Fermat's principle [12] 
UTD [13] 
Penetration 
Snell's law for transmission through slab [8] 
Fresnel equation [7] 
Scattering (upon small 
objects) 
Isotropic scattering [6] 
RCS-based scattering coefficient [6] 
Note: 
For reasons of simplicity and simulation speed, the maximum order of reflection on a path without 
diffraction is configurable from {1,2,3}; the maximum order of diffraction on a path without reflection is 
configurable from {1,2}; the path containing both reflection and diffraction has 1-order reflection and 1-
order diffraction, besides any potential penetrations; and the maximum order of penetration on a path is 
configurable, with the recommended value equal to 5.  
The outputs from Step 3 should at least contain following for each pair of link ends:  
- 
the LOS/NLOS flag to indicate whether a LOS propagation mechanism exists;  
- 
the number of deterministic propagation paths 
RT
L
 (also referred as deterministic clusters in Step 8. To avoid the 
unnecessary computation complexity, these 
RT
L
deterministic paths only include those paths whose powers are 


---

## Page 85

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
84
3GPP TR 38.901 version 14.3.0 Release 14
higher than 25dB below the maximum deterministic path power, where the path power is denoted as 
real
RT
lRT
P
,
 
and defined below);  
- 
for each deterministic path (
RT
l
-th path sorted in ascending order of path delay):  
- 
the flag indicating whether the deterministic path is generated with scattering upon random small objects; 
- 
the normalized path delay 
(
)
RT
RT
RT
RT
l
l
l
RT
l
τ
τ
τ
′
−
′
=
min
 and the first arrival absolute delay
(
)
RT
RT
l
l
τ′
min
 (with 
RT
lτ′  to 
be the real absolute propagation delay of the path); 
- 
angles of arrival and departure [
RT
AOA
lRT ,
φ
,
RT
ZOA
lRT ,
θ
,
RT
AOD
lRT ,
φ
,
RT
ZOD
lRT ,
θ
]; 
- 
the power 
real
RT
k
lRT
P
,
,
 for k-th frequency bin, and the path power 
∑
=
=
B
RT
RT
K
k
real
RT
k
l
B
real
RT
l
P
K
P
1
,
,
,
1
 
- 
the XPR 
RT
RT
lκ
of the path, where 
∑
=
=
B
RT
RT
K
k
RT
k
l
B
RT
l
K
1
,
1
κ
κ
 with 
RT
k
lRT ,
κ
 being the XPR for k-th frequency bin. 
- 
to support for true motion, i.e. the case when a trajectory is specified for UT, a path ID is associated for each 
deterministic path. The same ID is associated for a path across a number of UT locations as far as 1) it has 
same interaction types in the same order and 2) its interactions occur in same walls or other surfaces.  
 
The 
RT
L
 deterministic paths are sorted by normalized path delay (
RT
lRT
τ
) in ascending order. That is to say, 
RT
1
τ
= 0. 
 
If 
RT
L
=0 for a pair of link ends, the channel gain for this pair of link ends is assumed to be zero and the 
remaining steps are skipped with none of random cluster.  
Step 4: Generate large scale parameters e.g. delay spread, angular spreads and Ricean K factor for random clusters.  
 
The generation of large scale parameters takes into account cross correlation according to Table 7.5-6 and uses 
the procedure described in Subclause 3.3.1 of [14] with the square root matrix
)
0
(
MxM
C
being generated using 
the Cholesky decomposition and the following order of the large scale parameter vector: sM = [sK, sDS, sASD, sASA, 
sZSD, sZSA]T. Limit random RMS azimuth arrival and azimuth departure spread values to 104 degrees, i.e., ASA= 
min(ASA ,104°), ASD = min(ASD ,104°). Limit random RMS zenith arrival and zenith departure spread values 
to 52 degrees, i.e., ZSA = min(ZSA,52°), ZSD = min(ZSD,52°). For the parameter selection from Table 7.5-6, 
the LOS/NLOS condition determined in Step 3 is applied.  
Step 5: Generate delays (denoted as {
RC
τ
}) for random clusters. 
 
Delays are drawn randomly according to the exponential delay distribution  
 
(
)
n
RC
n
X
ln
τ
μ
τ
−
=
′
 
(8.4-1) 
 
where 
⎭
⎬
⎫
⎩
⎨
⎧
=
∑
=
RT
RT
RT
L
l
RT
l
RT
RC
L
1
1
,
max
τ
μ
μ
τ
τ
, Xn ~ uniform(0,1), and cluster index n = 0,…, 
RC
L′
 with 
RC
L′
 to be 
configurable. A recommended value for 
RC
L′
 is the number of clusters given in Table 7.5-6.  
 
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
−
+
′
+
=
∑
=
RT
RT
RT
L
l
RT
l
RT
RC
RT
L
r
L
L
r
1
1
DS
1
DS
τ
μ
τ
τ
τ
, where rτ is the delay distribution proportionality factor given 
in Table 7.5-6.  
 
Normalise the delays by subtracting the minimum delay and sort the normalised delays to ascending order: 


---

## Page 86

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
85
3GPP TR 38.901 version 14.3.0 Release 14
 
( )
(
)
τ
τ
τ
τ
C
n
n
n
′
−
′
=
min
sort
 
(8.4-2) 
 
where 
τ
C  is the additional scaling of delays to compensate for the effect of LOS peak addition to the delay 
spread, and is depending on the heuristically determined Ricean K-factor [dB] as generated in Step 4: 
 
⎩
⎨
⎧
+
+
−
=
condition
 
NLOS
1
condition
 
LOS
000017
.0
0002
.0
0433
.0
7705
.0
3
2
K
K
K
Cτ
 
(8.4-3) 
 
For the delay used in cluster power generation in Step 6, the scaling factor 
τ
C  is always 1.  
 
The n-th random cluster is removed if n=0 or 
th
RT
l
n
RT
τ
τ
τ
<
−
 for any of 1≤lRT≤LRT, where τth is given by 
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
−
⋅
=
0
1
1
ln
p
RC
th
τμ
τ
, and 
0p is the configurable probability for cluster inter-arrival interval to be less than 
τth. For example, set 
0p =0.2 to obtain τth=0.223
RC
τμ
. 
 
Denote 
RC
n
τ
 for 1≤n≤LRC as the delays of the LRC random clusters that remain after the cluster removal. 
Step 6: Generate powers (denoted as 
real
RC
iP
,
for 1≤i≤LRC) for random clusters. 
 
Cluster powers for the random clusters are calculated assuming a single slope exponential power delay profile. 
First, the virtual powers (denoted as 
virtual
RC
iP
,
 for 1≤i≤LRC) of random clusters and virtual powers (denoted as 
virtual
RT
jP
,
 for 1≤j≤LRT) of deterministic clusters are calculated as following.  
 
Denote: 
 
10
,
10
DS
1
exp
RC
i
r
r
V
RC
i
RC
i
Ζ
−
⋅⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
−
−
=
τ
τ
τ
 
(8.4-4) 
 
10
,
10
DS
1
exp
RT
j
r
r
V
RT
j
RT
j
Ζ
−
⋅⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
−
−
=
τ
τ
τ
 
(8.4-5) 
 
where Ζi,RC and Ζj,RT are the per cluster shadowing terms in [dB] and meet distribution of N(0, ζ2
 ). Then, 
 
,
1
1
1
1
RC
RT
RC
RC virtual
i
i
L
L
RC
RT
i
j
i
j
V
P
A
V
V
=
=
=
⋅
+
+
∑
∑
 
(8.4-6) 
 
(
)1
1
1
1
1
1
,
−
⋅
+
+
+
⋅
+
=
∑
∑
=
=
j
A
A
V
V
V
A
P
RT
RC
L
j
RT
j
L
i
RC
i
RT
j
virtual
RT
j
δ
 
(8.4-7) 
 
In the case of LOS condition, A=KR with KR being the Ricean K-factor obtained in Step 4 and converted to linear 
scale; otherwise, A=0. The real power (including effects of pathloss) per random cluster in k-th frequency bin is 
given by 


---

## Page 87

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
86
3GPP TR 38.901 version 14.3.0 Release 14
 
virtual
RC
i
L
j
virtual
RT
j
L
j
real
RT
k
j
real
RC
k
i
P
P
P
P
RT
RT
,
1
,
1
,
,
,
,
⋅
=
∑
∑
=
=
 
(8.4-8) 
 
for 1≤i≤LRC and 
B
K
k ≤
≤
1
. Similar to path power of deterministic cluster, the path power of i-th random 
cluster is calculated as 
 
∑
=
=
B
K
k
real
RC
k
i
B
real
RC
i
P
K
P
1
,
,
,
1
. 
(8.4-9) 
Step 7: Generate arrival angles and departure angles for both azimuth and elevation, for each random cluster. 
For azimuth angles of the n-th random cluster:  
The composite PAS in azimuth of all random clusters is modelled as wrapped Gaussian (see Table 7.5-6). The 
AOAs are determined by applying the inverse Gaussian function with input parameters 
real
RC
nP
,
and RMS angle 
spread ASA  
 
(
)
φ
φ
C
P
P
P
real
RT
j
real
RC
i
j
i
real
RC
n
AOA
n
⎟⎠
⎞
⎜⎝
⎛
−
=
′
,
,
,
,
,
,
max
ln
)
4.1
/
ASA
(
2
 
(8.4-10) 
with constant 
φ
C  defined as 
 
 
(
)
⎪⎩
⎪⎨
⎧
+
−
−
⋅
=
NLOS
for 
,
LOS
for 
,
0001
.0
002
.0
028
.0
1035
.1
NLOS
3
2
NLOS
φ
φ
φ
C
K
K
K
C
C
 
(8.4-11) 
where 
NLOS
φ
C
 is defined as a scaling factor related to the total number of clusters and is given in Table 7.5-2. 
In the LOS case, constant 
φ
C  also depends on the Ricean K-factor K in [dB], as generated in Step 4. Additional 
scaling of the angles is required to compensate for the effect of LOS peak addition to the angle spread. 
Assign positive or negative sign to the angles by multiplying with a random variable Xn with uniform 
distribution to the discrete set of {1,–1}, and add component 
(
)
(
)
2
7
ASA
,0
~ N
Yn
 to introduce random 
variation 
 
AOA
center
n
AOA
n
n
AOA
n
Y
X
,
,
,
φ
φ
φ
+
+
′
=
 
(8.4-12) 
where 
AOA
center,
φ
is calculated as 
 
(
)⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⋅
=
∑
=
RT
L
l
RT
AOA
l
real
RT
l
AOA
center
j
P
1
,
,
,
exp
arg
φ
φ
 
(8.4-13) 
Note that 
RT
AOA
l,
φ
 shall be given in radians here. 
The generation of AOD (φn,AOD) follows a procedure similar to AOA as described above. 
 
For zenith angles of the n-th random cluster:  


---

## Page 88

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
87
3GPP TR 38.901 version 14.3.0 Release 14
The generation of ZOA assumes that the composite PAS in the zenith dimension of all random clusters is 
Laplacian (see Table 7.5-6). The ZOAs are determined by applying the inverse Laplacian function with input 
parameters 
real
RC
nP
,
 and RMS angle spread ZSA 
 
(
)
θ
θ
C
P
P
P
real
RT
j
real
RC
i
j
i
real
RC
n
ZOA
n
⎟⎠
⎞
⎜⎝
⎛
−
=
′
,
,
,
,
,
,
max
ln
ZSA
 
(8.4-14) 
with 
θ
C  defined as 
 
(
)
⎩
⎨
⎧
+
−
+
⋅
=
NLOS
for 
 ,
LOS
for 
 ,
0002
.0
0077
.0
0.0339
1.3086
NLOS
3
2
NLOS
θ
θ
θ
C
K
K
K
C
C
, 
(8.4-15) 
where 
NLOS
θ
C
 is a scaling factor related to the total number of clusters and is given in Table 7.5-4. 
In the LOS case, constant 
θ
C  also depends on the Ricean K-factor K in [dB], as generated in Step 4. Additional 
scaling of the angles is required to compensate for the effect of LOS peak addition to the angle spread.  
 
Assign positive or negative sign to the angles by multiplying with a random variable Xn with uniform 
distribution to the discrete set of {1,–1}, and add component 
(
)
(
)
2
7
ZSA
,0
~ N
Yn
 to introduce random 
variation 
 
ZOA
n
ZOA
n
n
ZOA
n
Y
X
θ
θ
θ
+
+
′
=
,
,
 
(8.4-16) 
where 
0
90
=
ZOA
θ
 if the UT is located indoors and 
ZOA
center
ZOA
,
θ
θ
=
 if the UT is located outdoors, where 
ZOA
center,
θ
 is calculated as 
 
(
)⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⋅
=
∑
=
RT
L
l
RT
ZOA
l
real
RT
l
ZOA
center
j
P
1
,
,
,
exp
arg
θ
θ
 
(8.4-17) 
Note that 
RT
ZOA
l,
θ
 shall be given in radians here. 
The generation of ZOD follows the same procedure as ZOA described above except equation (8.4-16) is 
replaced by  
 
ZOD
offset
ZOD
center
n
ZOD
n
n
ZOD
n
Y
X
,
,
,
,
μ
θ
θ
θ
+
+
+
′
=
 
(8.4-18) 
 
where variable Xn is with uniform distribution to the discrete set of {1,–1}, 
(
)
(
)
2
7
ZSD
,0
~ N
Yn
, 
ZOD
offset,
μ
is given in Tables 7.5-7 to 7.5-10. 
Step 8: Merge deterministic clusters and random clusters.  
 
First, remove any deterministic or random cluster with less than -25 dB power compared to max{
real
RT
jP
,
,
real
RC
iP
,
} for all 1≤j≤LRT and 1≤i≤LRC. Then, simply put the remaining deterministic clusters and random 
clusters into single set of clusters, and meanwhile maintain an attribute for each cluster to indicate whether the 
cluster is a deterministic cluster or a random cluster. 
Step 9: Generate ray delays and ray angle offsets inside each cluster, where the cluster can be either random or 
deterministic. 
Denote M as the number of rays per cluster, where M=1 if the cluster corresponds to n=1 in the LOS case, 
otherwise the value of M is given in Table 7.5-6. 


---

## Page 91

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
90
3GPP TR 38.901 version 14.3.0 Release 14
 
10
/
,
,
10
m
n
X
m
n
=
κ
 
(8.4-26) 
where 
)
,
(
~
2
XPR
XPR
,
σ
μ
N
X
m
n
 is Gaussian distributed with 
XPR
σ
 given from Table 7.5-6. If n-th cluster is 
a deterministic cluster, 
RT
lRT
κ
μ
10
log
10
=
; otherwise, 
XPR
μ
μ =
 is given in Table 7.5-6.  
Note: 
m
n
X ,  is independently drawn for each ray and each cluster. 
 
Step 12: Draw initial random phases 
Draw random initial phase {
}
φφ
φθ
θφ
θθ
m
n
m
n
m
n
m
n
,
,
,
,
,
,
,
Φ
Φ
Φ
Φ
 for each ray m of each cluster n and for four different 
polarisation combinations (θθ, θϕ, ϕθ, ϕϕ). The distribution for initial phases is uniform within (-π,π). 
In the LOS case, calculate an initial phase 
0
3
2
λ
π
D
LOS
d
−
=
Φ
 for both θθ and ϕϕ polarisations, where d3D is 
the 3D distance between transmitter and receiver and λ0=c/fc is the wavelength of the modelled propagation 
link. 
Step 13: Generate channel coefficients for each cluster n and each receiver and transmitter element pair u, s. 
In case of NLOS, the channel coefficients of ray m in cluster n for a link between Rx antenna u and Tx antenna s 
at time t in k-th frequency bin can be calculated as 
 
( )
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
(
)
⎟
⎠
⎞
⎜
⎝
⎛
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⋅
⋅
⎟
⎠
⎞
⎜
⎝
⎛
+
⋅
⎥
⎦
⎤
⎢
⎣
⎡⋅
⎥
⎥
⎦
⎤
⎢
⎢
⎣
⎡
Φ
Φ
Φ
Φ
⎥
⎦
⎤
⎢
⎣
⎡
=
+
−
−
−
tv
r
c
f
j
P
d
r
d
r
c
f
j
F
F
j
j
j
j
F
F
t
H
T
m
n
rx
k
t
f
BL
f
OL
k
m
n
s
tx
T
m
n
tx
u
rx
T
m
n
rx
k
AOD
m
n
ZOD
m
n
s
tx
AOD
m
n
ZOD
m
n
s
tx
m
n
m
n
m
n
m
n
m
n
m
n
T
AOA
m
n
ZOA
m
n
u
rx
AOA
m
n
ZOA
m
n
u
rx
k
m
n
s
u
k
m
n
k
m
n
.
ˆ
2
exp
10
.
ˆ
.
ˆ
2
exp
,
,
exp
exp
exp
exp
,
,
,
,
20
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
1
,
,
1
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
,
π
π
φ
θ
φ
θ
κ
κ
φ
θ
φ
θ
φ
θ
φφ
φθ
θφ
θθ
φ
θ
 
(8.4-27) 
where Frx,u,θ and Frx,u,ϕ are the receive antenna element u field patterns in the direction of the spherical basis 
vectors, θˆ  and φˆ  respectively, Ftx,s,θ and Ftx,s,ϕ are the transmit antenna element s field patterns in the direction 
of the spherical basis vectors, θˆ  and φˆ  respectively. The delay (TOA) for ray m in cluster n for a link between 
Rx antenna u and Tx antenna s is given by: 
 
s
tx
T
m
n
tx
c
u
rx
T
m
n
rx
c
m
n
n
m
n
s
u
d
r
d
r
,
,
,
1
,
,
,
1
,
,
,
,
.
ˆ
.
ˆ
−
−
′
+
=
τ
τ
τ
 
(8.4-28) 
For the m-th ray within n-th cluster, 
m
n
rxr
,
,
ˆ
 is the spherical unit vector with azimuth arrival angle 
AOA
m
n
,
,
φ
 and 
elevation arrival angle 
ZOA
m
n
,
,
θ
, given by 
 
⎥
⎥
⎥
⎦
⎤
⎢
⎢
⎢
⎣
⎡
=
ZOA
m
n
AOA
m
n
ZOA
m
n
AOA
m
n
ZOA
m
n
m
n
rxr
,
,
,
,
,
,
,
,
,
,
,
,
cos
sin
sin
cos
sin
ˆ
θ
φ
θ
φ
θ
 
(8.4-29) 
m
n
txr
,
,ˆ
 is the spherical unit vector with azimuth departure angle 
AOD
m
n
,
,
φ
 and elevation departure angle 
ZOD
m
n
,
,
θ
, given by 
 
⎥
⎥
⎥
⎦
⎤
⎢
⎢
⎢
⎣
⎡
=
ZOD
m
n
AOD
m
n
ZOD
m
n
AOD
m
n
ZOD
m
n
m
n
txr
,
,
,
,
,
,
,
,
,
,
,
,
cos
sin
sin
cos
sin
ˆ
θ
φ
θ
φ
θ
 
(8.4-30) 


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


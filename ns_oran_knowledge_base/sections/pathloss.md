# Section: Pathloss

> Extracted from 3GPP TR 38.901 — pages: [4, 10, 12, 25, 26, 27, 28, 29, 30, 31, 33, 39, 42, 45, 54, 78, 86]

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

## Page 26

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
25
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.4.1-1: Pathloss models 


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

## Page 30

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
29
3GPP TR 38.901 version 14.3.0 Release 14
tw
PL
 is characterized as: 
 
∑
=
−
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
×
−
=
N
i
L
i
npi
tw
i
material
p
1
10
10
_
10
log
10
PL
PL
 
(7.4-3) 
npi
PL
 is an additional loss is added to the external wall loss to account for non-perpendicular incidence; 
f
b
a
L
i
material
i
material
i
material
⋅
+
=
_
_
_
, is the penetration loss of material i, example values of which can be found in 
Table 7.4.3-1; 
ip  is proportion of i-th materials, where 
1
1
=
∑
=
N
i
ip
; and N is the number of materials. 
Table 7.4.3-1: Material penetration losses 
Material 
Penetration loss [dB] 
Standard multi-pane glass 
f
L
2.0
2
glass
+
=
 
IRR glass 
f
L
3.0
23
IIRglass
+
=
 
Concrete 
f
L
4
5
concrete
+
=
 
Wood 
f
L
12
.0
85
.4
wood
+
=
 
Note: 
f is in GHz 
 
Table 7.4.3-2 gives 
tw
PL
, 
in
PL  and σP for two O2I penetration loss models. The O2I penetration is UT-specifically 
generated, and is added to the SF realization in the log domain. 
Table 7.4.3-2: O2I building penetration loss model 
  
Path loss through external wall: 
tw
PL
 in [dB] 
Indoor loss: 
in
PL
 in [dB] 
Standard deviation: 
σP in [dB] 
Low-loss model 
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⋅
+
⋅
−
−
−
10
10
10
concrete
glass
10
7.0
10
3.0
log
10
5
L
L
 
0.5 
in
2D−
d
 
4.4 
High-loss model 
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
⋅
+
⋅
−
−
−
10
10
10
concrete
IIRglass
10
3.0
10
7.0
log
10
5
L
L
 
0.5 
in
2D−
d
 
6.5 
 
in
2D−
d
 is minimum of two independently generated uniformly distributed variables between 0 and 25 m for UMa and 
UMi-Street Canyon, and between 0 and 10 m for RMa. 
in
2D−
d
 shall be UT-specifically generated. 
Both low-loss and high-loss models are applicable to UMa and UMi-Street Canyon.  
Only the low-loss model is applicable to RMa.  
The composition of low and high loss is a simulation parameter that should be determined by the user of the channel 
models, and is dependent on the use of metal-coated glass in buildings and the deployment scenarios. Such use is 
expected to differ in different markets and regions of the world and also may increase over years to new regulations and 
energy saving initiatives. Furthermore, the use of such high-loss glass currently appears to be more predominant in 
commercial buildings than in residential buildings in some regions of the world (see note).  
Note: 
One example survey for the US market can be found in [5]. The survey does not necessarily be 
representative for all the scenarios. Other ratios outside of the survey should not be precluded. 
For backwards compatibility with TR 36.873 [3], the following building penetration model should be used for UMa and 
UMi single-frequency simulations at frequencies below 6 GHz.  


---

## Page 31

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
30
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.4.3-3. O2I building penetration loss model for single-frequency simulations <6 GHz 
Parameter 
Value 
 
20 dB 
 
0.5 
in
2D−
d
 
with 
in
2D−
d
 being a single, link-specific, uniformly distributed variable between 0 
and 25 m 
 
0 dB 
 
7 dB (note: replacing the respective value in Table 7.4.1-1) 
 
7.4.3.2 
O2I car penetration loss 
The pathloss incorporating O2I car penetration loss is modelled as in the following: 
 
(
)
2
b
PL
PL
P
μ,σ
Ν
+
=
 
(7.4-4) 
where 
b
PL  is the basic outdoor path loss given in Subclause 7.4.1. μ = 9, and σP = 5. The car penetration loss shall be 
UT-specifically generated. Optionally, for metallized car windows, μ = 20 can be used. The O2I car penetration loss 
models are applicable for at least 0.6-60 GHz.  
7.4.4 
Autocorrelation of shadow fading 
The long-term (log-normal) fading in the logarithmic scale around the mean path loss PL (dB) is characterized by a 
Gaussian distribution with zero mean and standard deviation. Due to the slow fading process versus distance Δx  
(Δx is in the horizontal plane), adjacent fading values are correlated. Its normalized autocorrelation function R(Δx) can 
be described with sufficient accuracy by the exponential function ITU-R Rec. P.1816 [18] 
 
(
)
cor
d
x
x
R
Δ
−
=
Δ
e
 
(7.4-5) 
with the correlation length dcor being dependent on the environment, see the correlation parameters for shadowing and 
other large scale parameters in Table 7.5-6 (Channel model parameters). In a spatial consistency procedure in Subclause 
7.6.3, the cluster specific random variables are also correlated following the exponential function with respect to 
correlation distances in the two dimensional horizontal plane. 
7.5 
Fast fading model 
The radio channel realizations are created using the parameters listed in Table 7.5-1. The channel realizations are 
obtained by a step-wise procedure illustrated in Figure 7.5-1 and described below. It has to be noted that the geometric 
description covers arrival angles from the last bounce scatterers and respectively departure angles to the first scatterers 
interacted from the transmitting side. The propagation between the first and the last interaction is not defined. Thus, this 
approach can model also multiple interactions with the scattering media. This indicates also that e.g., the delay of a 
multipath component cannot be determined by the geometry. In the following steps, downlink is assumed. For uplink, 
arrival and departure parameters have to be swapped.  
Note: the channel generation in this subclause is enough for at least the following cases. 
- 
Case 1: For low complexity evaluations 
- 
Case 2: To compare with earlier simulation results,  
- 
Case 3: When none of the additional modelling components are turned on.  
For other advanced simulations, e.g., spatially consistency, large bandwidth and arrays, oxygen absorption, blockage, 
etc., some of the additional modelling components of Subclause 7.6 should be considered. 
tw
PL
in
PL
P
σ
SF
σ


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

## Page 42

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
41
3GPP TR 38.901 version 14.3.0 Release 14
Cluster ASA (
ASA
c
) in [deg] 
17 
22 
8 
11 
15 
8 
Cluster ZSA (
ZSA
c
) in [deg] 
7 
7 
3 
7 
7 
3 
Per cluster shadowing std ζ [dB] 
3 
3 
4 
3 
3 
4 
Correlation distance in 
the horizontal plane [m] 
DS 
7 
10 
10 
30 
40 
10 
ASD 
8 
10 
11 
18 
50 
11 
ASA 
8 
9 
17 
15 
50 
17 
SF 
10 
13 
7 
37 
50 
7 
Κ 
15 
N/A 
N/A 
12 
N/A 
N/A 
ZSA
12 
10 
25 
15 
50 
25 
ZSD
12 
10 
25 
15 
50 
25 
fc is carrier frequency in GHz; d2D is BS-UT distance in km. 
NOTE 1: DS = rms delay spread, ASD = rms azimuth spread of departure angles, ASA = rms azimuth spread of arrival angles, ZSD = rms zenith spread of departure angles, 
ZSA = rms zenith spread of arrival angles, SF = shadow fading, and K = Ricean K-factor. 
NOTE 2: The sign of the shadow fading is defined so that positive SF means more received power at UT than predicted by the path loss model. 
NOTE 3: All large scale parameters are assumed to have no correlation between different floors. 
NOTE 4: The following notation for mean (μlgX=mean{log10(X) }) and standard deviation (σlgX=std{log10(X) }) is used for logarithmized parameters X.  
NOTE 5: For all considered scenarios the AOD/AOA distributions are modelled by a wrapped Gaussian distribution, the ZOD/ZOA distributions are modelled by a Laplacian 
distribution and the delay distribution is modelled by an exponential distribution. 
NOTE 6: For UMa and frequencies below 6 GHz, use fc = 6 when determining the values of the frequency-dependent LSP values  
NOTE 7: For UMi and frequencies below 2 GHz, use fc = 2 when determining the values of the frequency-dependent LSP values  
 


---

## Page 45

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
44
3GPP TR 38.901 version 14.3.0 Release 14
Cluster ASA (
ASA
c
) in [deg] 
3 
3 
3 
8 
11 
Cluster ZSA (
ZSA
c
) in [deg] 
3 
3 
3 
9 
9 
Per cluster shadowing std ζ [dB] 
3 
3 
3 
6 
3 
Correlation distance in the 
horizontal plane [m] 
DS 
50 
36 
36 
8 
5 
ASD 
25 
30 
30 
7 
3 
ASA 
35 
40 
40 
5 
3 
SF 
37 
120 
120 
10 
6 
Κ 
40 
N/A 
N/A 
4 
N/A 
ZSA
15 
50 
50 
4 
4 
ZSD
15 
50 
50 
4 
4 
fc is carrier frequency in GHz; d2D is BS-UT distance in km. 
NOTE 1: DS = rms delay spread, ASD = rms azimuth spread of departure angles, ASA = rms azimuth spread of arrival angles, ZSD = rms zenith spread of departure angles, ZSA = 
rms zenith spread of arrival angles, SF = shadow fading, and K = Ricean K-factor. 
NOTE 2: The sign of the shadow fading is defined so that positive SF means more received power at UT than predicted by the path loss model. 
NOTE 3: The following notation for mean (μlgX=mean{log10(X) }) and standard deviation (σlgX=std{log10(X) }) is used for logarithmized parameters X.  
NOTE 4: Void.  
NOTE 5: For all considered scenarios the AOD/AOA distributions are modelled by a wrapped Gaussian distribution, the ZOD/ZOA distributions are modelled by a Laplacian 
distribution and the delay distribution is modelled by an exponential distribution. 
NOTE 6: For InH and frequencies below 6 GHz, use fc = 6 when determining the values of the frequency-dependent LSP values  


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


# Section: Delay Spread

> Extracted from 3GPP TR 38.901 — pages: [4, 5, 9, 33, 34, 39, 41, 42, 44, 45, 48, 49, 53, 54, 61, 63, 68, 71, 74, 76, 77, 78, 79, 80, 85, 89, 90, 93, 94]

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

## Page 34

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
33
3GPP TR 38.901 version 14.3.0 Release 14
Cholesky decomposition and the following order of the large scale parameter vector: sM = [sSF, sK, sDS, sASD, sASA, sZSD, 
sZSA]T.  
These LSPs for different BS-UT links are uncorrelated, but the LSPs for links from co-sited sectors to a UT are the 
same. In addition, these LSPs for the links of UTs on different floors are uncorrelated.  
Limit random RMS azimuth arrival and azimuth departure spread values to 104 degrees, i.e., ASA= min(ASA, 104°), 
ASD = min(ASD, 104°). Limit random RMS zenith arrival and zenith departure spread values to 52 degrees, i.e., ZSA = 
min(ZSA, 52°), ZSD = min(ZSD, 52°). 
 
Small scale parameters: 
Step 5: Generate cluster delays 
n
τ . 
Delays are drawn randomly from the delay distribution defined in Table 7.5-6. With exponential delay distribution 
calculate 
 
(
)
n
n
X
r
ln
DS
τ
τ
−
=
′
, 
(7.5-1) 
Where rτ is the delay distribution proportionality factor, Xn ~ uniform(0,1), and cluster index n = 1,…,N. With uniform 
delay distribution the delay values 
n
τ′  are drawn from the corresponding range. Normalise the delays by subtracting the 
minimum delay and sort the normalised delays to ascending order: 
 
( )
(
)
n
n
n
τ
τ
τ
′
−
′
=
min
sort
. 
(7.5-2) 
In the case of LOS condition, additional scaling of delays is required to compensate for the effect of LOS peak addition 
to the delay spread. The heuristically determined Ricean K-factor dependent scaling constant is 
 
3
2
000017
.0
0002
.0
0433
.0
7705
.0
K
K
K
C
+
+
−
=
τ
, 
(7.5-3) 
where K [dB] is the Ricean K-factor as generated in Step 4. The scaled delays 
 
τ
τ
τ
C
n
LOS
n
/
=
, 
(7.5-4) 
are not to be used in cluster power generation. 
 
Step 6: Generate cluster powers 
nP . 
Cluster powers are calculated assuming a single slope exponential power delay profile. Power assignment depends on 
the delay distribution defined in Table 7.5-6. With exponential delay distribution the cluster powers are determined by 
 
 
(7.5-5) 
where 
(
)
2
,0
~
ζ
N
Zn
 is the per cluster shadowing term in [dB]. Normalize the cluster powers so that the sum of all 
cluster powers is equal to one, i.e.,  
 
∑=
′
′
=
N
n
n
n
n
P
P
P
1
 
(7.5-6) 
In the case of LOS condition an additional specular component is added to the first cluster. Power of the single LOS ray 
is: 
10
10
DS
1
exp
n
r
r
P
n
n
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
′
τ
τ
τ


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

## Page 49

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
48
3GPP TR 38.901 version 14.3.0 Release 14
 
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
−
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
−
⋅
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
−
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
−
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
′
−
=
′
ZSD
ZOD
,
,
ZSA
ZOA
,
,
ASD
AOD
,
,
ASA
AOA
,
,
DS
,
,
2
exp
2
exp
2
exp
2
exp
exp
c
c
c
c
c
P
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
α
α
α
α
τ
 
(7.6-6) 
and 
DS
c
, 
ASA
c
, 
ASD
c
, and 
ZSA
c
 are respectively the intra-cluster delay spread and the corresponding intra-cluster 
angular spread that are given in Table 7.5-6. The cluster zenith spread of departure is given by 
 
lgZSD
10
8
3
ZSD
μ
=
c
, 
(7.6-7) 
with 
lgZSD
μ
 being defined in Tables 7.5-7, 7.5-8, 7.5-9, and 7.5-10. 
4. The number of rays per cluster shall be calculated as follows: 
 
(
)
{
}
max
ZOD
AOD
,
20
,
max
min
M
M
M
M
M
t
=
 
(7.6-8) 
where: 
- 
⎡
⎤
B
kc
Mt
DS
4
=
 
- 
⎥⎥
⎤
⎢⎢
⎡
⋅
⋅
=
λ
π
180
4
ASD
AOD
h
D
kc
M
 
- 
⎥⎥
⎤
⎢⎢
⎡
⋅
⋅
=
λ
π
180
4
ZSD
ZOD
v
D
kc
M
 
- 
max
M
 is the upper limit of M , and it should be selected by the user of channel model based on the trade-off 
between simulation complexity and accuracy. 
- 
h
D  and 
v
D  are the array size in m in horizontal and vertical dimension, B is bandwidth in Hz, 
ASD
c
 and 
ZSD
c
 
are the cluster spreads in degrees, and λ  is the wavelength. 
- 
k  is a "sparseness" parameter with value 0.5. 
It is noted that each MPC may have different AOD, ZOD, and delay. 
7.6.3 
Spatial consistency  
7.6.3.1 
Spatial consistency procedure 
A new procedure, namely a spatial consistency procedure, can be used for both cluster-specific and ray-specific 
random variables to be generated in various channel generation steps in Subclause 7.5, so that they are spatially 
consistent for drop-based simulations. Alternatively, this can be used together with Procedure B described in Subclause 
7.6.3.2 for spatially consistent mobility simulations.  
The procedure can be considered as a 2D random process (in the horizontal plane) given the UT locations based on the 
parameter-specific correlation distance values for spatial consistency, specified in Table 7.6.3.1-2. The cluster specific 
random variables include: 
- 
Cluster specific random delay in Step 5; 
- 
Cluster specific shadowing in Step 6; and 


---

## Page 53

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
52
3GPP TR 38.901 version 14.3.0 Release 14
 
10
ZOD
,
ZOA
,
AOD
,
AOA
,
10
ZSD
2
exp
ZSA
2
exp
ASD
2
exp
ASA
2
exp
DS
exp
n
Z
n
n
n
n
n
nP
−
⋅⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
′
−
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
′
−
⋅
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
′
−
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
′
−
⎟
⎠
⎞
⎜
⎝
⎛
′
−
=
′
θ
θ
φ
φ
τ
 
(7.6-17) 
where 
)
,0
(
~
2
ζ
N
Z n
 (autocorrelation distance same as for shadow fading) is the per cluster shadowing term in [dB]. 
Delay spread DS and angular spreads ASA, ASD, ZSA, ZSDare generated in Step 4 of Subclause 7.5. 
Normalize the cluster powers so that the sum of all cluster powers is equal to one, i.e.,  
 
∑=
′
′
=
N
n
n
n
n
P
P
P
1
 
(7.6-17a) 
In the case of LOS condition, substitute DS with 
DS
2
1
⋅
+
R
K
 and {ASA, ASD, ZSA, ZSD} with {
ASA
1
⋅
+
R
K
, 
ASD
1
⋅
+
R
K
, 
ZSA
1
⋅
+
R
K
, 
ZSD
1
⋅
+
R
K
} respectively to preserve the delay and 
angular spreads. 
R
K  is the Ricean K-factor as generated in Step 4 converted to linear scale. Furthermore, an additional 
specular component is added to the first cluster. Power of the single LOS ray is: 
 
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
 
(7.6-17b) 
and the cluster powers are not normalized as in equation (7.6-17a), but: 
 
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
 
(7.6-17c) 
where δ(.) is Dirac's delta function. 
Assign the power of each ray within a cluster as Pn / M, where M is the number of rays per cluster. 
 
Step 7b: Apply offset angles 
The ray AOA angles are determined by 
 
m
ASA
LOS
n
m
n
c
α
φ
φ
φ
+
+
′
=
AOA
,
AOA
,
AOA
,
,
 
(7.6-17d) 
where 
AOA
LOS,
φ
 is the LOS direction defined in the network layout description, see Step1c. 
The generation of AOD (
AOD
m
n
,
,
φ
) follows a procedure similar to AOA as described above. 
The ZOA angles are determined by 
 
m
ZSA
ZOA
n
m
n
c
α
θ
φ
θ
+
+
′
=
ZOA
,
ZOA
,
,
 
(7.6-17e) 
where 
0
90
=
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
The ZOA angles are determined by  
 
m
ZOD
offset
ZOD
LOS
n
m
n
α
μ
θ
φ
θ
μ
)
10
)(
8
3
(
lgZSD
,
,
ZOD
,
ZOD
,
,
+
+
+
′
=
 
(7.6-17f) 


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

## Page 79

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
78
3GPP TR 38.901 version 14.3.0 Release 14
7.8.2 
Full calibration  
The calibration parameters for full calibration including the fast fading modelling can be found in Table 7.8-2. 
Unspecified parameters in Table 7.8-2 are the same as those in Table 7.8-1. When P=2, X-pol (+/-45 degree) is used for 
BS antenna configuration 1 and X-pol (0/+90 degree) is used for UT antenna configuration. The calibration results 
based on TR 38.900 V14.0.0 can be found in R1-165975. 
Table 7.8-2: Simulation assumptions for full calibration 
Parameter 
Values 
Scenarios 
UMa, UMi-street Canyon, Indoor-office (open office) 
Carrier Frequency 
6 GHz, 30 GHz, 60GHz, 70GHz 
Bandwidth 
20MHz for 6GHz, and 100MHz for 30GHz, 60 GHz and 70 GHz  
BS Tx power 
44 dBm for UMi-Street Canyon, 49 for UMa at 6GHz 
35 dBm at 30GHz, 60 GHz and 70 GHz for UMa and UMi-Street canyon 
24 dBm for Indoor for all carrier frequencies 
BS antenna 
configurations 
Config 1: M = 4,N = 4,P = 2, Mg = 1, Ng = 2, dH = dV = 0.5λ, dH,g = dV,g = 2.5λ … calibration 
metrics 1), 2), 3) are calibrated 
Config 2: Mg = Ng = 1, M = N = 2, P = 1 … calibration metrics 1), 2), 4) are calibrated 
BS port mapping 
Config 1: all 16 elements for each polarization on each panel are mapped to a single CRS port; 
panning angles of the two subarrays: (0,0) degs; same downtilt angles as used for the large-
scale calibrations 
Config 2: each antenna element is mapped to one CRS port  
UT antenna 
configurations 
Mg = Ng = 1, M = N = 1, P = 2 
 
UT distribution  
Following TR36.873 for UMa and UMi, (3D dropping) 
uniform dropping for indoor with minimum distance (2D) of 0 m 
UT attachment  
Based on RSRP (formula) from CRS port 0 
Polarized antenna 
modelling 
Model-2 in TR36.873 
UT array orientation 
ΩUT,α  uniformly distributed on [0,360] degree, ΩUT,β = 90 degree, ΩUT,γ = 0 degree 
UT antenna pattern 
Isotropic 
Metrics 
1) Coupling loss – serving cell  
2) Wideband SIR before receiver without noise 
3) CDF of Delay Spread and Angle Spread (ASD, ZSD, ASA, ZSA) from the serving cell 
(according to circular angle spread definition of TR 25.996)  
4)  
CDF of largest (1st) PRB singular values (serving cell) at t=0 plotted in 10*log10 scale. 
CDF of smallest (2nd) PRB singular values (serving cell) at t=0 plotted in 10*log10 scale. 
CDF of the ratio between the largest PRB singular value and the smallest PRB singular value 
(serving cell) at t=0 plotted in 10*log10 scale. 
 
Note: The PRB singular values of a PRB are the eigenvalues of the mean covariance matrix in 
the PRB. 
 
7.8.3 
Calibration of additional features  
The calibration parameters for the calibration of oxygen absorption, large bandwidth and large antenna array, spatial 
consistency, and blockage can be respectively found in Table 7.8-3, 7.8-4, 7.8-5, and 7.8-6. Unspecified parameters in 
these tables are the same as those in Tables 7.8-1 and 7.8-2. When P=2, X-pol (+/-45 degree) is used for BS antenna 
configuration 1 and X-pol (0/+90 degree) is used for UT antenna configuration. The calibration results based on TR 
38.900 V14.0.0 can be found in R1-1700990. 


---

## Page 80

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
79
3GPP TR 38.901 version 14.3.0 Release 14
Table 7.8-3: Simulation assumptions for calibration for oxygen absorption 
Parameter 
Values 
Scenarios 
UMi-street Canyon 
Carrier Frequency 
60 GHz 
BS antenna 
configurations 
M = 4, N = 4, P = 2, Mg = 1, Ng = 2, dH = dV = 0.5λ, dH,g = dV,g = 2.5λ  
BS port mapping 
all 16 elements for each polarization on each panel are mapped to a single CRS port; panning 
angles of the two subarrays: (0,0) degs; same downtilt angles as used for the large-scale 
calibrations 
Calibration method 
Drop multiple users in the multiple cells randomly, and collect the following metrics for each 
user after attachment. 
Metrics 
1) CDF of coupling loss (serving cell) 
2) Wideband SINR before receiver – determined from RSRP (formula) from CRS port 0  
3) CDF of Delay Spread from the serving cell 
 
Table 7.8-4: Simulation assumptions for calibration for large bandwidth and large antenna array 
Parameter 
Values 
Scenarios 
UMi-street Canyon 
Carrier Frequency 
30GHz 
Bandwidth 
2GHz 
BS antenna 
configurations 
M = 8, N = 8, P = 2, Mg = 1, Ng = 4, dH = dV = 0.5λ, dH,g = dV,g = 4λ  
BS port mapping 
all 64 elements for each polarization on each panel are mapped to a single CRS port; panning 
angles of the two subarrays: (0,0) degs; same downtilt angles as used for the large-scale 
calibrations 
The number of rays 
per cluster 
NMPC = 40 
Calibration method 
Drop multiple users in the multiple cells randomly, and collect the following metrics for each 
user after attachment. 
Metrics 
1) CDF of coupling loss (serving cell) 
2) Wideband SINR before receiver – determined from RSRP (formula) from CRS port 0 
3) CDF of largest (1st) PRB singular values (serving cell) at t=0 plotted in 10*log10 scale 
 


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

## Page 89

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
88
3GPP TR 38.901 version 14.3.0 Release 14
When 
1
=
B
K
:  
The relative delay of m-th ray within n-th cluster is given by 
0
, =
′ m
n
τ
 for m = 1,…,M. 
The azimuth angle of arrival (AOA) for the m-th ray in n-th cluster is given by 
 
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
 
(8.4-19) 
where 
ASA
c
 is the cluster-wise rms azimuth spread of arrival angles (cluster ASA) in Table 7.5-6, and offset 
angle αm is given in Table 7.5-3. 
AOA
n,
φ
 equals to the AOA angle output from Step 3 if n-th cluster is 
deterministic cluster, and equals to the AOA angle (8.4-12) in Step 7 if n-th cluster is random cluster. 
 
The generation of AOD (φn,m,AOD) follows a procedure similar to AOA as described above. 
The zenith angle of arrival (ZOA) for the m-th ray in n-th cluster is given by 
 
m
ZSA
ZOA
n
ZOA
m
n
c
α
θ
θ
+
=
,
,
,
 
(8.4-20) 
where 
ZSA
c
 is the cluster-wise rms spread of ZOA (cluster ZOA) in Table 7.5-6, and offset angle αm is given in 
Table 7.5-3. Assuming that 
ZOA
m
n
,
,
θ
 is wrapped within [0, 360°], if 
]
360
,
180
[
,
,
°
°
∈
ZOA
m
n
θ
, then
ZOA
m
n
,
,
θ
is 
set to 
)
360
(
,
,
ZOA
m
n
θ
−
°
. 
ZOA
n,
θ
 equals to the ZOA angle output from Step 3 if n-th cluster is deterministic 
cluster, and equals to the ZOA angle (8.4-16) in Step 7 if n-th cluster is random cluster. 
The zenith angle of departure (ZOD) for the m-th ray in n-th cluster is given by 
 
m
ZOD
n
ZOD
m
n
α
θ
θ
μ
)
10
)(
8
/
3
(
lgZSD
,
,
,
+
=
 
(8.4-21) 
where 
lgZSD
μ
 is the mean of the ZSD log-normal distribution. 
ZOD
n,
θ
 equals to the ZOD angle output from 
Step 3 if n-th cluster is deterministic cluster, and equals to the ZOD angle (8.4-18) in Step 7 if n-th cluster is 
random cluster. 
When 
1
>
B
K
:  
The relative delay of m-th ray within n-th cluster is given by 
{
}
(
)
m
n
M
m
m
n
m
n
,
1
,
,
min
sort
τ
τ
τ
′′
−
′′
=
′
≤
≤
 that are sorted in 
ascending order, where 
(
)
DS
,
2
0,
unif
~
c
m
n
τ ′′
, with the cluster delay spread as given in Table 7.5-6. 
(
)
b
a,
unif
 denotes the continuous uniform distribution on the interval [
]
b
a,
. Note that 
m
n,
τ ′′
 shall be the 
independently generated.  
The azimuth angles (AOA and AOD) and zenith angles (ZOA and ZOD) for the m-th ray in n-th cluster in each 
frequency bin is given by 
 
ZOD
m
n
ZOD
n
ZOD
m
n
ZOA
m
n
ZOA
n
ZOA
m
n
AOD
m
n
AOD
n
AOD
m
n
AOA
m
n
AOA
n
AOA
m
n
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
θ
θ
θ
θ
θ
θ
φ
φ
φ
φ
φ
φ
′
+
=
′
+
=
′
+
=
′
+
=
 
(8.4-22) 
for m = 1,…,M, where 
}
|
{,
AOD
AOA
n
φ
and 
}
|
{,
ZOD
ZOA
n
θ
 equal to the {AOA,AOD} and {ZOA, ZOD} angle outputs 
from Step 3 if n-th cluster is deterministic cluster, and equal to the {AOA,AOD} and {ZOA, ZOD} angle in 
Step 7 if n-th cluster is random cluster; and 


---

## Page 90

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
89
3GPP TR 38.901 version 14.3.0 Release 14
 
(
)
(
)
(
)
(
)1
1
unif
2
~
1
1
unif
2
~
1
1
unif
2
~
1
1
unif
2
~
ZSD
,
,
ZSA
,
,
ASD
,
,
ASA
,
,
,
-
c
,
-
c
,
-
c
,
-
c
ZOD
m
n
ZOA
m
n
AOD
m
n
AOA
m
n
θ
θ
φ
φ
′
′
′
′
 
(8.4-23) 
with the respective cluster angular spreads as given in Tables 7.5-6 to 7.5-10. 
Assuming that 
ZOA
m
n
,
,
θ
is wrapped within [0, 360°], if 
]
360
,
180
[
,
,
°
°
∈
ZOA
m
n
θ
, then
ZOA
m
n
,
,
θ
is set to 
)
360
(
,
,
ZOA
m
n
θ
−
°
. 
Step 10: Generate power of rays in each cluster, where coupling of rays within a cluster for both azimuth and elevation 
could be needed. 
Given 
k
nP ,  as the real power in k-th frequency bin for the n-th cluster (either deterministic or random) obtained 
from Step 8, 
When 
1
=
B
K
:  
Couple randomly AOD angles φn,m,AOD to AOA angles φn,m,AOA within a cluster n. Couple randomly ZOD angles 
ZOD
m
n
,
,
θ
 with ZOA angles 
ZOA
m
n
,
,
θ
using the same procedure. Couple randomly AOD angles φn,m,AOD with 
ZOD angles 
ZOD
m
n
,
,
θ
within a cluster n. 
The power of m-th ray in n-th cluster and in k-th frequency bin is given by 
M
P
P
k
n
k
m
n
,
,
,
=
 for m = 1,…,M. 
When 
1
>
B
K
:  
The power of m-th ray in n-th cluster and in k-th frequency bin is given by 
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
k
n
k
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
,
,
 for 
m = 1,…,M, where  
 
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
′
−
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
′
−
⋅
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
′
−
⎟
⎟
⎠
⎞
⎜
⎜
⎝
⎛
′
−
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
′
−
=
′
ZSD
,
,
ZSA
,
,
ASD
,
,
ASA
,
,
DS
,
,
2
exp
2
exp
2
exp
2
exp
exp
c
c
c
c
c
P
ZOD
m
n
ZOA
m
n
AOD
m
n
AOA
m
n
m
n
m
n
θ
θ
φ
φ
τ
 
(8.4-24) 
and 
DS
c
, 
ASA
c
, 
ASD
c
, and 
ZSA
c
 are respectively the intra-cluster delay spread and the corresponding intra-
cluster angular spreads that are given in Table 7.5-6. The cluster zenith spread of departure is given by 
 
lgZSD
10
8
3
ZSD
μ
=
c
, 
(8.4-25) 
with 
lgZSD
μ
 being defined in Tables 7.5-7, 7.5-8, 7.5-9, and 7.5-10. 
 
Step 11: Generate XPRs 
Generate the cross polarization power ratios (XPR) κ for each ray m of each cluster n. XPR is log-Normal 
distributed. Draw XPR values as 


---

## Page 93

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
92
3GPP TR 38.901 version 14.3.0 Release 14
Annex A: 
Further parameter definitions 
A.1 
Calculation of angular spread 
Based on the circular standard deviation in directional statistics, the following expression for the angular spread AS in 
radians is proposed 
 
(
)
,
,
1
1
,
1
1
exp
AS
2ln
N
M
n m
n m
n
m
N
M
n m
n
m
j
P
P
φ
=
=
=
=
⎛
⎞
⎜
⎟
⎜
⎟
=
−
⎜
⎟
⎜
⎟
⎝
⎠
∑∑
∑∑
 
(A-1) 
where 
 is the power for the mth subpath of the nth path and 
 is the subpaths angle (either AOA, AOD, ZOA, 
ZOD) given in radians. 
A.2 
Calculation of mean angle 
The power weighted mean angle is given by 
 
(
)
⎭⎬⎫
⎩⎨⎧
=
∑∑
=
=
N
n
M
m
m
n
m
n
P
j
1
1
,
,
exp
arg
φ
μφ
 
(A-2) 
where 
 is the power for the mth subpath of the nth path and 
 is the subpaths angle (either AOA, AOD, ZOA, 
ZOD) given in radians. 
 
m
nP ,
m
n,
φ
m
nP ,
m
n,
φ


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


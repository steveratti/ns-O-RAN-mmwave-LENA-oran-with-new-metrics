# Section: Oxygen Absorption

> Extracted from 3GPP TR 38.901 — pages: [4, 31, 46, 47, 79, 80, 92]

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

## Page 47

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
46
3GPP TR 38.901 version 14.3.0 Release 14
mobility, and simulations of blockage effects. These modelling components affect some of the steps between Step 1 and 
Step 12 in Subclause 7.5.  
These extensions are computationally more expensive and might not be required in all evaluation cases. 
7.6.1 
Oxygen absorption 
Oxygen absorption loss is applied to the cluster responses generated in Step 11 in Subclause 7.5. The additional loss, 
OLn(fc) for cluster n at centre frequency fc is modelled as: 
 
))
(
(
1000
)
(
)
(
3
Δ
+
⋅
+
⋅
=
τ
τ
α
n
D
c
c
n
c
d
f
f
OL
 [dB] 
(7.6-1) 
where: 
- 
α(fc) is frequency dependent oxygen loss [dB/km] characterized in Table 7.6.1-1; 
- 
c is the speed of light [m/s]; and d3D is the distance [m]; 
- 
τn is the n-th cluster delay [s] in Step 11 in Subclause 7.5; 
- 
τ∆ is 0 in the LOS case and min(
n
τ′ ) otherwise, where min(
n
τ′ ) is the minimum delay in Step 5. 
For centre frequencies not specified in this table, the frequency dependent oxygen loss α(fc) is obtained from a linear 
interpolation between two loss values corresponding to the two adjacent centre frequencies of the centre frequency fc. 
Table 7.6.1-1 Frequency dependent oxygen loss α(f) [dB/km] 
f in [GHz] 
0-52 
53 
54 
55 
56 
57 
58 
59 
60 
61 
62 
63 
64 
65 
66 
67 
68-100 
α(f) in [dB/km] 
0 
1 
2.2 
4 
6.6 
9.7 
12.6 
14.6 
15 
14.6 
14.3 
10.5 
6.8 
3.9 
1.9 
1 
0 
 
For large channel bandwidth, first transform the time-domain channel response of each cluster (all rays within one 
cluster share common oxygen absorption loss for simplicity) into frequency-domain channel response, and apply the 
oxygen absorption loss to the cluster's frequency-domain channel response for frequency fc + Δf within the considered 
bandwidth. The oxygen loss, OLn(fc+ Δf) for cluster n at frequency fc+ Δf is modelled as: 
 
3
(
)
(
)
(
(
))
1000
c
n
c
D
n
f
f
OL
f
f
d
c
α
τ
τ Δ
+ Δ
+ Δ
=
⋅
+ ⋅
+
 [dB] 
(7.6-2) 
where: 
- 
α(fc+ Δf) is the oxygen loss (dB/km) at frequency fc+ Δf characterized in Table 7.6.1-1. Note that Δf is in [-B/2, 
B/2], where B is the bandwidth. Linear interpolation is applied for frequencies not provided in Table 7.6.1-1. 
The final frequency-domain channel response is obtained by the summation of frequency-domain channel responses of 
all clusters. 
Time-domain channel response is obtained by the reverse transform from the obtained frequency-domain channel 
response. 
7.6.2 
Large bandwidth and large antenna array 
7.6.2.1 
Modelling of the propagation delay  
The modelling in this subclause applies only when the bandwidth B is greater than c/D Hz, where 
- 
D is the maximum antenna aperture in either azimuth or elevation (m) 
- 
c is the speed of light (m/s) 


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

## Page 92

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
91
3GPP TR 38.901 version 14.3.0 Release 14
Also, 
u
rx
d
, is the location vector of receive antenna element u and 
s
tx
d
, is the location vector of transmit antenna 
element s, κn,m is the cross polarisation power ratio in linear scale. If polarisation is not considered, the 2x2 
polarisation matrix can be replaced by the scalar 
(
)
m
n
j
,
exp Φ
 and only vertically polarised field patterns are 
applied. 
The Doppler frequency component is calculated from the arrival angles (AOA, ZOA), and the UT velocity 
vector v  with speed v, travel azimuth angle ϕv, elevation angle θv and is given by  
 
[
]
T
v
v
v
v
v
v
v
θ
φ
θ
φ
θ
cos
sin
sin
cos
sin
.
=
, 
(8.4-31) 
 In case of LOS, the channel coefficient is calculated in the same way as in (8.4-27) except for n=1: 
 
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
⎡
⎥
⎦
⎤
⎢
⎣
⎡
Φ
−
Φ
⎥
⎦
⎤
⎢
⎣
⎡
=
=
=
+
−
=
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
F
F
t
H
T
LOS
rx
k
t
f
BL
f
OL
k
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
k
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
LOS
LOS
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
k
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
.
ˆ
.
ˆ
2
exp
,
,
exp
0
0
exp
,
,
,
20
,
,1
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
,1
,
,
1
,
1
,
π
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
(8.4-32) 
where the corresponding delay (TOA) for cluster n=1 for a link between Rx antenna u and Tx antenna s is 
given by 
s
tx
T
LOS
tx
c
u
rx
T
LOS
rx
c
n
n
s
u
d
r
d
r
,
,
1
,
,
1
1
,
,
.
ˆ
.
ˆ
−
−
=
=
τ
τ
. 
In (8.4-27) and (8.4-32), the oxygen absorption loss, OLn,m(f), for each ray m in cluster n at carrier frequency f is 
modelled as  
 
OLn,m(f) = α(f)/1000 · c · 
(
)⎥⎦
⎤
⎢⎣
⎡
′
+
′
+
RT
RT
l
l
m
n
n
τ
τ
τ
min
,
 [dB] 
(8.4-33) 
where: 
- 
α(f) is the frequency dependent oxygen loss per distance (dB/km) characterized in Subclause 7.6.1; 
- 
c is speed of light (m/s); and 
- 
n
τ  is the delay (s) obtained from Step 3 for deterministic clusters and from Step 5 for random clusters. 
(
)
RT
RT
l
l
τ′
min
 is from the output of Step 3.  
In (8.4-27) and (8.4-32), blockage modelling is an add-on feature. If the blockage model is applied, the blockage 
loss, BLn,m(f,t) in unit of dB, for each ray m in cluster n at carrier frequency f and time t is modelled in the same 
way as given in Subclause 7.6.4; otherwise BLn,m(f,t)=0dB for all f and t. 


---


# Section: Fast Fading

> Extracted from 3GPP TR 38.901 — pages: [4, 14, 31, 32, 37, 38, 39, 48, 51, 54, 64, 68, 77, 78, 79, 83, 91, 92]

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

## Page 14

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
13
3GPP TR 38.901 version 14.3.0 Release 14
Table 6.3-1: Channel measurement capabilities 
 
6 - 20 GHz 
20 - 30 GHz 
30 - 60 GHz 
>60 GHz 
Urban macro 
CMCC 
Nokia/Aalborg 
Nokia/Aalborg 
NYU 
  
Urban micro 
Aalto University 
CMCC 
Ericsson 
Intel/Fraunhofer HHI 
Nokia/Aalborg 
NTT DOCOMO 
Orange 
AT&T 
Aalto University 
CMCC 
Huawei 
Intel/Fraunhofer HHI 
Nokia/Aalborg 
NTT DOCOMO 
NYU 
Qualcomm 
Samsung 
CATT 
KT  
ETRI 
ITRI/CCU 
ZTE 
AT&T 
Huawei 
Intel/Fraunhofer HHI 
NTT DOCOMO 
Qualcomm 
CATT 
ETRI 
ITRI/CCU 
ZTE 
AT&T 
Aalto University 
Huawei 
Intel/Fraunhofer HHI 
NYU 
Indoor 
Aalto University 
CMCC 
Ericsson 
Huawei 
Intel/Fraunhofer HHI 
Nokia/Aalborg 
NTT DOCOMO 
Orange 
AT&T 
Alcatel-Lucent 
Aalto University 
BUPT 
CMCC 
Huawei 
Intel/Fraunhofer HHI 
Nokia/Aalborg 
NTT DOCOMO 
NYU 
Qualcomm 
Samsung 
CATT 
KT 
ETRI 
ITRI/CCU 
ZTE 
AT&T 
Ericsson 
Huawei 
Intel/Fraunhofer HHI 
NTT DOCOMO 
NYU 
Qualcomm 
CATT 
ETRI 
ITRI/CCU 
ZTE 
AT&T 
Aalto University 
Huawei 
Intel/Fraunhofer HHI 
NYU 
O2I 
Ericsson 
Huawei 
Intel/Fraunhofer HHI 
Nokia/Aalborg 
NTT DOCOMO 
Orange 
AT&T 
Alcatel-Lucent 
Ericsson 
Huawei 
Intel/Fraunhofer HHI 
NTT DOCOMO 
NYU 
Samsung 
KT 
AT&T 
Ericsson 
Huawei  
Intel/Fraunhofer HHI 
NTT DOCOMO 
AT&T 
Huawei  
Intel/Fraunhofer HHI 
 
6.4 
Modelling objectives 
The requirements for channel modelling are as follows. 
- 
Channel model SI should take into account the outcome of RAN-level discussion in the '5G' requirement study 
item 
- 
Complexity in terms of Description, Generating channel coefficients, development complexity and Simulation 
time should be considered.  
- 
Support frequency range up to 100 GHz.  
- 
The critical path of the SI is 6 – 100 GHz 
- 
Take care of mmW propagation aspects such as blocking and atmosphere attenuation. 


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

## Page 32

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
31
3GPP TR 38.901 version 14.3.0 Release 14
 
 
Figure 7.5-1 Channel coefficient generation procedure 
 
 
nˆ
θˆ
φˆ
θ
z
x
y
φ
Figure 7.5-2: Definition of a global coordinate system showing the zenith angle θ and the azimuth 
angle ϕ. θ=0° points to zenith and θ=+90° points to the horizon.  
The spherical basis vectors θˆ  and φˆ shown above are defined based on the direction of propagation
nˆ . 
 


---

## Page 37

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
36
3GPP TR 38.901 version 14.3.0 Release 14
Finally add offset angles αm from Table 7.5-3 to the cluster angles 
 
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
, 
(7.5-18) 
where cZSA is the cluster-wise rms spread of ZOA (cluster ZSA) in Table 7.5-6. Assuming that 
ZOA
m
n
,
,
θ
is wrapped 
within [0, 360°], if 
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
The generation of ZOD follows the same procedure as ZOA described above except equation (7.5-16) is replaced by  
 
ZOD
offset
ZOD
LOS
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
, 
(7.5-19) 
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
is given 
in Tables 7.5-6/7/8 and equation (7.5-18) is replaced by  
 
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
 
(7.5-20) 
where 
lgZSD
μ
is the mean of the ZSD log-normal distribution.  
In the LOS case, the generation of ZOD follows the same procedure as ZOA described above using equation (7.5-17). 
 
Step 8: Coupling of rays within a cluster for both azimuth and elevation 
Couple randomly AOD angles φn,m,AOD to AOA angles φn,m,AOA within a cluster n, or within a sub-cluster in the case of 
two strongest clusters (see Step 11 and Table 7.5-3). Couple randomly ZOD angles 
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
using the same procedure. Couple randomly AOD angles φn,m,AOD with ZOD angles 
ZOD
m
n
,
,
θ
within a cluster n 
or within a sub-cluster in the case of two strongest clusters. 
 
Step 9: Generate the cross polarization power ratios 
Generate the cross polarization power ratios (XPR) κ for each ray m of each cluster n. XPR is log-Normal distributed. 
Draw XPR values as 
 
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
, 
(7.5-21) 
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
 and 
XPR
μ
 from Table 7.5-6.  
Note: 
m
n
X ,  is independently drawn for each ray and each cluster. 
The outcome of Steps 1-9 shall be identical for all the links from co-sited sectors to a UT.  
 
Coefficient generation: 
Step 10: Draw initial random phases 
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
 for each ray m of each cluster n and for four different polarisation 
combinations (θθ, θϕ, ϕθ, ϕϕ). The distribution for initial phases is uniform within (-π,π). 
 
Step 11: Generate channel coefficients for each cluster n and each receiver and transmitter element pair u, s. 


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

## Page 83

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
82
3GPP TR 38.901 version 14.3.0 Release 14
Figure 8.4-1 and described below. In the following steps, downlink is assumed. For uplink, arrival and departure 
parameters have to be swapped.  
 
 
Figure 8.4-1: Channel coefficient generation procedure 
Step-wise procedure: 
Step 1: Set environment and import digitized map accordingly  
a) Choose scenario. Choose a global coordinate system and define zenith angle θ, azimuth angle ϕ, and spherical 
basis vectors θˆ, φˆ as shown in Figure 7.5-2. 
b) Import digitized map according to the chosen scenario. The digitized map should at least contain the following 
information:  
- 
The 3D geometric information for each of major structures involving with buildings or rooms. The external 
building walls and internal room walls are represented by surfaces and identified by the coordinates of the 
vertices on each wall.  
- 
The material and thickness of each wall as well as the corresponding electromagnetic properties including 
permittivity and conductivity.  
- 
Random small objects in certain scenarios (e.g, UMi outdoor) 
The format of digitized map, including additional information besides above-mentioned, is per implementation wise 
and out of scope of this description.  
Step 2: Set network layout, and antenna array parameters 
a) Give number of BS and UT.  
b) Give 3D locations of BS and UT, and calculate LOS AOD (ϕLOS,AOD), LOS ZOD (θLOS,ZOD), LOS AOA (ϕLOS,AOA), 
LOS ZOA (θLOS,ZOA) of each BS and UT in the global coordinate system 
c) Give BS and UT antenna field patterns Frx and Ftx in the global coordinate system and array geometries 
d) Give BS and UT array orientations with respect to the global coordinate system. BS array orientation is defined 
by three angles ΩBS,α (BS bearing angle), ΩBS,β (BS downtilt angle) and ΩBS,γ (BS slant angle). UT array 
orientation is defined by three angles ΩUT,α (UT bearing angle), ΩUT,β (UT downtilt angle) and ΩUT,γ (UT slant 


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


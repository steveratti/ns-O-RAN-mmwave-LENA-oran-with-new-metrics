# Section: Antenna

> Extracted from 3GPP TR 38.901 — pages: [4, 5, 8, 9, 16, 19, 22, 23, 24, 33, 38, 61, 68, 74, 75, 76, 79, 82, 83, 91]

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

## Page 8

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
7
3GPP TR 38.901 version 14.3.0 Release 14
[15] 
3GPP TR36.101: "User Equipment (UE) radio transmission and reception". 
[16] 
3GPP TR36.104: "Base Station (BS) radio transmission and reception". 
[17] 
Asplund, H., Medbo, J., Göransson, B., Karlsson, J., Sköld, J.: "A simplified approach to applying 
the 3GPP spatial channel model", in Proc. of PIMRC 2006. 
[18] 
ITU-R Rec. P.1816: "The prediction of the time and the spatial profile for broadband land mobile 
services using UHF and SHF bands". 
[19] 
ITU-R Rec. P.2040-1: "Effects of building materials and structures on radiowave propagation 
above about 100 MHz", International Telecommunication Union Radiocommunication Sector 
ITU-R, 07/2015. 
[20] 
ITU-R Rec. P.527-3: "Electrical characteristics of the surface of the earth", International 
Telecommunication Union Radiocommunication Sector ITU-R, 03/1992. 
[21] 
Jordan, E.C., Balmain, K.G.: "Electromagnetic Waves and Radiating Systems", Prentice-Hall Inc., 
1968. 
[22] 
3GPP TD RP-162469: "Study on New Radio (NR) Access Technology". 
3 
Definitions, symbols and abbreviations 
3.1 
Definitions 
For the purposes of the present document, the terms and definitions given in TR 21.905 [1] apply. 
3.2 
Symbols 
For the purposes of the present document, the following symbols apply: 
A  
antenna radiation power pattern  
max
A
 
maximum attenuation 
d2D 
2D distance between Tx and Rx 
d3D 
3D distance between Tx and Rx 
H
d
 
antenna element spacing in horizontal direction 
V
d  
antenna element spacing in vertical direction 
f 
frequency 
fc 
center frequency / carrier frequency 
Frx,u,θ 
Receive antenna element u field pattern in the direction of the spherical basis vector 
 
Frx,u,ϕ 
Receive antenna element u field pattern in the direction of the spherical basis vector 
 
Ftx,s,θ 
Transmit antenna element s field pattern in the direction of the spherical basis vector 
 
Frx,s,ϕ 
Transmit antenna element s field pattern in the direction of the spherical basis vector 
 
hBS 
antenna height for BS 
hUT 
antenna height for UT 
 
spherical unit vector of cluster n, ray m, for receiver 
 
spherical unit vector of cluster n, ray m, for transmitter 
α 
bearing angle 
β 
downtilt angle 
γ 
slant angle 
λ  
wavelength 
κ 
cross-polarization power ratio in linear scale 
μlgASA 
mean value of 10-base logarithm of azimuth angle spread of arrival 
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
m
n
txr
,
,
ˆ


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

## Page 16

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
15
3GPP TR 38.901 version 14.3.0 Release 14
LCS by formulae. The placement of an array within the GCS is defined by the translation between the GCS and a LCS. 
The orientation of the array with respect to the GCS is defined in general by a sequence of rotations (described in 
subclause 7.1.3). Since this orientation is in general different from the GCS orientation, it is necessary to map the vector 
fields of the array elements from the LCS to the GCS. This mapping depends only on the orientation of the array and is 
given by the equations in subclause 7.1.3. Note that any arbitrary mechanical orientation of the array can be achieved by 
rotating the LCS with respect to the GCS.  
7.1.3 
Transformation from a LCS to a GCS 
A GCS with coordinates (x, y, z, θ , φ ) and unit vectors (θˆ, φˆ) and an LCS with "primed" coordinates (x', y', z', '
θ , 'φ
) and "primed" unit vectors ( 'ˆθ , 'ˆφ ) are defined with a common origins in Figures 7.1.3-1 and 7.1.3-2. Figure 7.1.3-1 
illustrates the sequence of rotations that relate the GCS (gray) and the LCS (blue). Figure 7.1.3-2 shows the coordinate 
direction and unit vectors of the GCS (gray) and the LCS (blue). Note that the vector fields of the array antenna 
elements are defined in the LCS. In Figure 7.1.3-1 we consider an arbitrary 3D-rotation of the LCS with respect to the 
GCS given by the angles α, β, γ. The set of angles α, β, γ can also be termed as the orientation of the array antenna with 
respect to the GCS.  
Note that the transformation from a LCS to a GCS depends only on the angles α, β, γ. The angle α is called the bearing 
angle, β is called the downtilt angle and γ is called the slant angle. 
 
 
 
Figure 7.1.3-1: Orienting the LCS (blue) with 
respect to the GCS (gray) by a sequence of 3 
rotations: α, β, γ. 
Figure 7.1.3-2: Definition of spherical 
coordinates and unit vectors in both the GCS 
and LCS. 
Let 
)'
,'
('
φ
θ
A
denote an antenna element pattern in the LCS and 
)
,
(
φ
θ
A
denote the same antenna element pattern in the 
GCS. Then the two are related simply by  
 
)'
,'
('
)
,
(
φ
θ
φ
θ
A
A
=
 
(7.1-1) 
with '
θ  and 'φ  given by (7.1-7) and (7.1-8). 
Let us denote the polarized field components in the LCS by 
)'
,'
(
'
φ
θ
θ
F′
, 
)'
,'
(
'
φ
θ
φ
F′
and in the GCS by 
)
,
(
φ
θ
θ
F
, 
)
,
(
φ
θ
φ
F
. Then they are related by equation (7.1-11).  
Any arbitrary 3D rotation can be specified by at most 3 elemental rotations, and following the framework of 
Figure 7.1.3-1, a series of rotations about the z, y& and x&& axes are assumed here, in that order. The dotted and double-


---

## Page 19

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
18
3GPP TR 38.901 version 14.3.0 Release 14
 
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
φ
θ
θ
φ
θ
φ
φ
θ
θ
φ
θ
θ
ψ
′
′
′
+
′
′
′
=
,
ˆ
,
ˆ
,
ˆ
,
ˆ
arg
R
j
R
T
T
 
(7.1-12) 
The dot products are readily computed using the Cartesian representation of the spherical unit vectors. The general 
expressions for these unit vectors are given by 
 
⎟
⎟
⎟
⎠
⎞
⎜
⎜
⎜
⎝
⎛
−
=
θ
φ
θ
φ
θ
θ
sin
sin
cos
cos
cos
ˆ
 
(7.1-13) 
and 
 
⎟
⎟
⎟
⎠
⎞
⎜
⎜
⎜
⎝
⎛
+
−
=
0
cos
sin
ˆ
φ
φ
φ
 
(7.1-14) 
The angle ψ can be expressed as a function of mechanical orientation (α, β, γ) and spherical position (θ, φ), and is given 
by  
 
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
−
+
−
+
−
−
+
−
=
α
φ
γ
β
α
φ
γ
α
φ
θ
β
θ
β
γ
α
φ
θ
γ
ψ
sin
cos
sin
cos
sin
cos
cos
sin
sin
cos
cos
sin
cos
sin
arg
j
(7.1-15) 
It can be shown that
ψ
cos
and
ψ
sin
can be expressed as: 
 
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
2
sin
sin
sin
cos
cos
sin
cos
cos
cos
1
cos
sin
sin
cos
cos
sin
sin
cos
cos
cos
θ
α
φ
γ
α
φ
γ
β
θ
γ
β
θ
α
φ
γ
α
φ
γ
β
θ
γ
β
ψ
−
−
−
+
−
−
−
−
−
=
(7.1-16) 
 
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
2
sin
sin
sin
cos
cos
sin
cos
cos
cos
1
cos
sin
sin
cos
sin
sin
θ
α
φ
γ
α
φ
γ
β
θ
γ
β
α
φ
γ
α
φ
γ
β
ψ
−
−
−
+
−
−
+
−
=
(7.1-17) 
 
7.1.4 
Transformation from an LCS to a GCS for downtilt angle only 
In this subclause equations are provided for the transformation from LCS to GCS assuming that the orientation of the 
LCS (with respect to the GCS) is such that the bearing angle α=0, the downtilt angle β is non-zero and the slant angle 
γ=0. In other words the y'-axis of the LCS is parallel to the y-axis of the GCS. Considering a BS antenna element the x-
axis of the GCS is aligned with the pointing direction of the sector. Mechanical downtilt is modelled as a rotation of the 
LCS around the y-axis. For zero mechanical downtilt the LCS coincides with the GCS.  
This transformation relates the spherical angles (θ ,φ ) in the global coordinate system to spherical angles ( '
θ , 'φ ) in 
the local (antenna-fixed) coordinate system and is defined as follows: 
 
(
)
β
θ
β
θ
φ
θ
cos
cos
sin
sin
cos
arccos
'
+
=
 
(7.1-18) 
 
(
)
θ
φ
β
θ
β
θ
φ
φ
sin
sin
sin
cos
cos
sin
cos
arg
'
j
+
−
=
 
(7.1-19) 
where β  is the mechanical tilt angle around the y-axis as defined in Figure 7.1.4. Note that the equations (7.1-7), (7.1-
8) reduce to equations (7.1-18), (7.1-19) if both α and γ are zero. 
The antenna element pattern 
)
,
(
φ
θ
A
in the GCS is related to the antenna element pattern 
)'
,'
('
φ
θ
A
in the LCS by the 
relation  
 
(
)
(
)'
,'
'
,
φ
θ
φ
θ
A
A
=
 
(7.1-20) 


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

## Page 23

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
22
3GPP TR 38.901 version 14.3.0 Release 14
- 
The antenna elements are uniformly spaced in the horizontal direction with a spacing of dH and in the vertical 
direction with a spacing of dV.  
- 
The antenna panel is either single polarized (P =1) or dual polarized (P =2).  
The rectangular panel array antenna can be described by the following tuple 
. 
 
Figure 7.3-1: Cross-polarized panel array antenna model 
The antenna radiation power pattern of each antenna element is generated according to Table 7.3-1. 
Table 7.3-1: Radiation power pattern of a single antenna element 
Parameter 
Values 
Vertical cut of the 
radiation power pattern 
(dB) 
(
)
[
]°
°
∈
′′
=
°
=
⎪⎭
⎪⎬
⎫
⎪⎩
⎪⎨
⎧
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
°
−
′′
−
=
°
=
′′
′′
′′
180
 ,
0
 
and
 
dB
30
,
65
with 
,
90
12
min
0
,
3dB
2
3dB
dB
θ
θ
θ
θ
φ
θ
V
V
SLA
SLA
A
 
 
Horizontal cut of the 
radiation power pattern 
(dB) 
(
)
[
]°
°
∈
′′
=
°
=
⎪⎭
⎪⎬
⎫
⎪⎩
⎪⎨
⎧
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
′′
−
=
′′
°
=
′′
′′
180
 ,
180
-
 
and
 
dB
30
,
65
with 
,
12
min
,
90
max
3dB
max
2
3dB
dB
φ
φ
φ
φ
φ
θ
A
A
A
 
 
3D radiation power 
pattern (dB) 
(
)
(
)
(
)
{
}
max
dB
dB
dB
,
,
90
0
,
min
)
,
(
A
A
A
A
φ
θ
φ
θ
φ
θ
′′
°
=
′′
′′
+
°
=
′′
′′
′′
−
−
=
′′
′′
′′
 
 
Maximum directional gain 
of an antenna element 
GE,max 
8 dBi 
 
7.3.1 
Antenna port mapping 
Legacy BS array antennas, i.e. uniform linear arrays with fix phase shifts between its M elements to obtain a beamtilt in 
vertical direction are modelled using complex weights 
 
(
)
⎟
⎠
⎞
⎜
⎝
⎛
−
−
=
etilt
V
m
d
m
j
M
w
θ
λ
π
cos
1
2
exp
1
 
(7.3-1) 
where m=1, …, M, 
etilt
θ
 is the electrical vertical steering angle defined between 0° and 180° (90° represents 
perpendicular to the array). λ  denotes the wavelength and 
V
d  the vertical element spacing. 
(
)
P
N
M
N
M
g
g
,
,
,
,
 ……
 ……
 ……
 ……
 ……
 ……
 ……


---

## Page 24

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
23
3GPP TR 38.901 version 14.3.0 Release 14
7.3.2 
Polarized antenna modelling 
In general the relationship between radiation field and power pattern is given by: 
 
(
)
(
)
2
2
,
,
)
,
(
φ
θ
φ
θ
φ
θ
φ
θ
′′
′′
′′
+
′′
′′
′′
=
′′
′′
′′
′′
′′
F
F
A
. 
(7.3-2) 
The following two models represent two options on how to determine the radiation field patterns based on a defined 
radiation power pattern. 
Model-1: 
In case of polarized antenna elements assume 
 is the polarization slant angle where 
 degrees corresponds to a 
purely vertically polarized antenna element and 
degrees correspond to a pair of cross-polarized antenna 
elements. Then the antenna element field components in θ′ and φ′  direction are given by 
 
(
)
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
′′
′′
′′
′′
′′
′′
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
+
+
−
+
=
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
′
′
′
′
′
′
′′
′′
′
′
φ
θ
φ
θ
ψ
ψ
ψ
ψ
φ
θ
φ
θ
φ
θ
φ
θ
,
,
cos
sin
sin
cos
,
,
F
F
F
F
 
(7.3-3) 
 
where 
, 
. 
Note that the zenith and the azimuth field components 
(
)
φ
θ
θ
′
′
′′
,
F
, 
(
)
φ
θ
φ
′
′
′′
,
F
, 
(
)
φ
θ
θ
′′
′′
′′′′
,
F
 and 
(
)
φ
θ
φ
′′
′′
′′′′
,
F
 are 
defined in terms of the spherical basis vectors of an LCS as defined in Subclause 7.1. The difference between the 
single-primed and the double-primed components is that the single-primed field components account for the 
polarization slant and the double-primed field components do not. For a single polarized antenna (purely vertically 
polarized antenna) we can write 
(
)
(
)
φ
θ
φ
θ
θ
′′
′′
′′
=
′′
′′
′′′′
,
,
A
F
 and 
(
)
0
,
=
′′
′′
′′′′
φ
θ
φ
F
 where 
(
)
φ
θ
′′
′′
′′
,
A
is the 3D 
antenna radiation power pattern as a function of azimuth angle 
 and zenith angle 
 in the LCS as defined in Table 
7.3-1 converted into linear scale. 
 
Model-2: 
In case of polarized antennas, the polarization is modelled as angle-independent in both azimuth and elevation, in an 
LCS. For a linearly polarized antenna, the antenna element field pattern, in the vertical polarization and in the horizontal 
polarization, are given by 
 
(
)
(
)
( )
ζ
φ
θ
φ
θ
θ
cos
,
,
′
′
′
=
′
′
′′
A
F
 
(7.3-4) 
and 
 
(
)
(
)
( )
ζ
φ
θ
φ
θ
φ
sin
,
,
′
′
′
=
′
′
′′
A
F
, 
(7.3-5) 
respectively, where 
 is the polarization slant angle and 
is the 3D antenna element power pattern as a 
function of azimuth angle, 
 and elevation angle, 
in the LCS. Note that 
 degrees correspond to a purely 
vertically polarized antenna element. The vertical and horizontal field directions are defined in terms of the spherical 
basis vectors, 
 and 
 respectively in the LCS as defined in Subclause 7.1.2. Also 
=
, 
= 
and 
= 
 as defined in Table 7.1-1. 
ζ
0
=
ζ
45
/−
+
=
ζ
(
)
2
sin
sin
sin
cos
cos
1
cos
sin
sin
sin
cos
cos
θ
φ
ζ
θ
ζ
θ
φ
ζ
θ
ζ
ψ
′
′
−
′
−
′
′
+
′
=
(
)
2
sin
sin
sin
cos
cos
1
cos
sin
sin
θ
φ
ζ
θ
ζ
φ
ζ
ψ
′
′
−
′
−
′
=
φ ′′
θ ′′
ζ
)
,
(
φ
θ
′
′
′
A
φ′
θ ′
0
=
ζ
θ′ˆ
φ′ˆ
)
,
(
φ
θ
′
′
′
A
)
,
(
φ
θ
′′
′′
′′
A
θ′
θ ′′
φ′
φ ′′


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


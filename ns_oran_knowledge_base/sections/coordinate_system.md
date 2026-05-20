# Section: Coordinate System

> Extracted from 3GPP TR 38.901 — pages: [4, 5, 8, 9, 15, 16, 17, 18, 19, 20, 22, 24, 32, 33, 35, 37, 38, 47, 51, 52, 57, 59, 68, 76, 77, 82, 83, 84, 87, 89, 90, 91, 92, 94]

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

## Page 15

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
14
3GPP TR 38.901 version 14.3.0 Release 14
- 
The model should be consistent in space, time and frequency 
- 
Support large channel bandwidths (up to 10% of carrier frequency) 
- 
Aim for the channel model to cover a range of coupling loss considering current typical cell sizes, e.g. up to km-
range macro cells. Note: This is to enable investigation of the relevance of the 5G system using higher frequency 
bands to existing deployments. 
- 
Accommodate UT mobility 
- 
Mobile speed up to 500 km/h.  
- 
Develop a methodology considering that model extensions to D2D and V2V may be developed in future SI. 
- 
Support large antenna arrays 
7 
Channel model(s) for 0.5-100 GHz 
7.1 
Coordinate system 
7.1.1 
Definition 
A coordinate system is defined by the x, y, z axes, the spherical angles and the spherical unit vectors as shown in Figure 
7.1.1. Figure 7.1.1 defines the zenith angle θ  and the azimuth angleφ  in a Cartesian coordinate system. Note that 
0
=
θ
points to the zenith and 
0
90
=
θ
points to the horizon. The field component in the direction of θˆ is given by 
θF
and the field component in the direction of φˆ is given by 
φ
F .  
 
nˆ
θˆ
φˆ
θ
z
x
y
φ
 
Figure 7.1.1: Definition of spherical angles and spherical unit vectors in a Cartesian coordinate 
system, where nˆ is the given direction, θˆ and φˆare the spherical basis vectors 
 
7.1.2 
Local and global coordinate systems 
A Global Coordinate System (GCS) is defined for a system comprising multiple BSs and UTs. An array antenna for a 
BS or a UT can be defined in a Local Coordinate System (LCS). An LCS is used as a reference to define the vector far-
field that is pattern and polarization, of each antenna element in an array. It is assumed that the far-field is known in the 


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

## Page 17

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
16
3GPP TR 38.901 version 14.3.0 Release 14
dotted marks indicate that the rotations are intrinsic, which means that they are the result of one (⋅) or two (⋅⋅) 
intermediate rotations. In other words, the y&  axis is the original y axis after the first rotation about z, and the x&&  axis is 
the original x axis after the first rotation about z and the second rotation about y& . A first rotation of α about z sets the 
antenna bearing angle (i.e. the sector pointing direction for a BS antenna element). The second rotation of β about y&  
sets the antenna downtilt angle. Finally, the third rotation of γ about x&&  sets the antenna slant angle. The orientation of 
the x, y and z axes after all three rotations can be denoted as x&&& , y&&&  and z&&& . These triple-dotted axes represents the final 
orientation of the LCS, and for notational purposes denoted as the x', y' and z' axes (local or "primed" coordinate 
system). 
In order to establish the equations for transformation of the coordinate system and the polarized antenna field patterns 
between the GCS and the LCS, it is necessary to determine the composite rotation matrix that describes the 
transformation of point (x, y, z) in the GCS into point (x', y', z') in the LCS. This rotation matrix is computed as the 
product of three elemental rotation matrices. The matrix to describe rotations about the z, y& and x&&  axes by the angles 
α, β and γ respectively and in that order is defined as 
 
( )
( )
( )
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
+
−
+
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
+
+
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
+
−
+
=
=
γ
γ
γ
γ
β
β
β
β
α
α
α
α
γ
β
α
cos
sin
0
sin
cos
0
0
0
1
cos
0
sin
0
1
0
sin
0
cos
1
0
0
0
cos
sin
0
sin
cos
X
Y
Z
R
R
R
R
 (7.1-2) 
The reverse transformation is given by the inverse of R, which is also equal to the transpose of R since it is orthogonal. 
 
(
)
(
)
(
)
T
Z
Y
X
R
R
R
R
R
=
−
−
−
=
−
α
β
γ
1
 
(7.1-3) 
The simplified forward and reverse composite rotation matrices are given by 
 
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
−
+
+
−
=
γ
β
γ
β
β
γ
α
γ
β
α
γ
α
γ
β
α
β
α
γ
α
γ
β
α
γ
α
γ
β
α
β
α
cos
cos
sin
cos
sin
sin
cos
cos
sin
sin
cos
cos
sin
sin
sin
cos
sin
sin
sin
cos
sin
cos
cos
sin
sin
sin
cos
cos
cos
R
(7.1-4) 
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
−
+
+
−
−
=
−
γ
β
γ
α
γ
β
α
γ
α
γ
β
α
γ
β
γ
α
γ
β
α
γ
α
γ
β
α
β
β
α
β
α
cos
cos
sin
cos
cos
sin
sin
sin
sin
cos
sin
cos
sin
cos
cos
cos
sin
sin
sin
cos
sin
sin
sin
cos
sin
cos
sin
cos
cos
1
R
(7.1-5) 
These transformations can be used to derive the angular and polarization relationships between the two coordinate 
systems.  
In order to establish the angular relationships, consider a point (x, y, z) on the unit sphere defined by the spherical 
coordinates (ρ=1, θ, φ), where ρ is the unit radius, θ is the zenith angle measured from the +z-axis, and φ is the azimuth 
angle measured from the +x-axis in the x-y plane. The Cartesian representation of that point is given by 
 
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
=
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
=
θ
φ
θ
φ
θ
ρ
cos
sin
sin
cos
sin
ˆ
z
y
x
 
(7.1-6) 
The zenith angle is computed as 
(
)
zˆ
ˆ
arccos
⋅
ρ
 and the azimuth angle as 
)ˆ
ˆ
ˆ
ˆ
arg(
ρ
ρ
⋅
+
⋅
y
j
x
, where xˆ , yˆ  and zˆ  
are the Cartesian unit vectors. If this point represents a location in the GCS defined by θ and φ, the corresponding 
position in the LCS is given by 
ρˆ
1
−
R
, from which local angles θ' and φ' can be computed. The results are given in 
equations (7.1-7) and (7.1-8). 


---

## Page 18

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
17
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
ρ
φ
θ
γ
β
α
θ
sin
sin
sin
cos
cos
sin
cos
cos
cos
acos
ˆ
1
0
0
arccos
,
;
,
,
'
1
−
−
−
+
=
⎟⎟
⎟
⎟
⎠
⎞
⎜⎜
⎜
⎜
⎝
⎛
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
−
R
T
(7.1-7) 
 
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
−
=
⎟⎟
⎟
⎟
⎠
⎞
⎜⎜
⎜
⎜
⎝
⎛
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
−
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
β
α
φ
θ
β
ρ
φ
θ
γ
β
α
φ
sin
sin
cos
cos
sin
sin
cos
sin
cos
cos
sin
cos
sin
cos
arg
ˆ
0
1
arg
,
;
,
,
'
1
j
R
j
T
(7.1-8) 
These formulae relate the spherical angles (θ, φ) of the GCS to the spherical angles (θ', φ') of the LCS given the rotation 
operation defined by the angles (α, β, γ). 
Let us denote the polarized field components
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
 in the GCS and
)'
,'
(
'
φ
θ
θF′
, 
)'
,'
(
'
φ
θ
φF′
 in the LCS. 
These are related by 
 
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
)⎟⎟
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
′
′
′
′
′
′
=
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛
′
′
φ
θ
φ
θ
φ
θ
φ
φ
θ
φ
φ
θ
θ
φ
θ
φ
φ
θ
φ
φ
θ
θ
φ
θ
θ
φ
θ
θ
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
,
ˆ
,
ˆ
,
ˆ
,
ˆ
,
ˆ
,
ˆ
,
ˆ
,
ˆ
,
,
F
F
R
R
R
R
F
F
T
T
T
T
 
(7.1-9) 
In this equation, θˆ  and φˆ  represent the spherical unit vectors of the GCS, and θ ′ˆ  and φ′ˆ are the representations in the 
LCS. The forward rotation matrix R transforms the LCS unit vectors into the GCS frame of reference. These pairs of 
unit vectors are orthogonal and can be represented as shown in Figure 7.1.3-3. 
 
 
Figure 7.1.3-3: Rotation of the spherical basis vectors by an angle ψ due to the orientation of the LCS 
with respect to the GCS 
Assuming an angular displacement of ψ between the two pairs of unit vectors, the rotation matrix of equation (7.1-9) 
can be further simplified as: 
 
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
′
′
′
′
′
′
ψ
ψ
ψ
ψ
ψ
ψ
π
ψ
π
ψ
φ
θ
φ
φ
θ
φ
φ
θ
θ
φ
θ
φ
φ
θ
φ
φ
θ
θ
φ
θ
θ
φ
θ
θ
cos
sin
sin
cos
cos
2
cos
2
cos
cos
,
ˆ
,
ˆ
,
ˆ
,
ˆ
,
ˆ
,
ˆ
,
ˆ
,
ˆ
R
R
R
R
T
T
T
T
(7.1-10) 
and equation (7.1-9) can be written as: 
 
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
′
′
′
′
′
′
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
 
(7.1-11) 
The angle ψ can be computed in numerous ways from equation (7.1-10), with one such way approach being  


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

## Page 20

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
19
3GPP TR 38.901 version 14.3.0 Release 14
with '
θ  and 'φ given by (7.1-18) and (7.1-19). 
             
 
nˆ
θˆ
φˆ
ψ
'ˆφ
'ˆθ
y
z
x
nˆ
β
β
'ˆφ
'ˆθ
θˆ
φˆ
'x
'
θ
'y
'z
'φ
Figure 7.1.4: Definition of angles and unit vectors when the LCS has been rotated an angle β  around 
the y-axis of the GCS 
For a mechanical tilt angle β , the global coordinate system field components 
)
,
(
φ
θ
θ
F
 and 
)
,
(
φ
θ
φ
F
, are calculated 
from the field components 
)'
,'
(
'
φ
θ
θF′
 and 
)'
,'
(
'
φ
θ
φF′
 of the radiation pattern in the local (antenna-fixed) coordinate 
system as:  
 
ψ
φ
θ
ψ
φ
θ
φ
θ
φ
θ
θ
sin
)'
,'
(
cos
)'
,'
(
)
,
(
'
'
F
F
F
′
−
′
=
 
(7.1-21) 
 
ψ
φ
θ
ψ
φ
θ
φ
θ
φ
θ
φ
cos
)'
,'
(
sin
)'
,'
(
)
,
(
'
'
F
F
F
′
+
′
=
 
(7.1-22) 
where '
θ  and 'φ  are defined as in (7.1-18) and (7.1-19), and ψ  is defined as: 
 
(
)
β
φ
β
θ
φ
β
θ
ψ
sin
sin
sin
cos
cos
cos
sin
arg
j
+
−
=
. 
(7.1-23) 
Note that the equation (7.1-15) is reduced to equation (7.1-23) if both α and γ are zero. 
As an example, in the horizontal cut, i.e., for 
°
= 90
θ
, equations (7.1-18), (7.1-19) and (7.1-23) become 
 
(
)
β
φ
θ
sin
cos
arccos
'=
 
(7.1-24) 
 
(
)
φ
β
φ
φ
sin
cos
cos
arg
'
j
+
=
 
(7.1-25) 
 
(
)
β
φ
β
ψ
sin
sin
cos
arg
j
+
=
 
(7.1-26) 
 
7.2 
Scenarios 
The detailed scenario description in this subclause can be used for channel model calibration. 
UMi-street canyon and UMa 
Details on UMi-street canyon and UMa scenarios are listed in Table 7.2-1.  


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

## Page 52

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
51
3GPP TR 38.901 version 14.3.0 Release 14
 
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
k
n
k
n
Δ
⋅
−
=
−
−
−
−
−
−
1
ZOA
,
1
1
AOA
,
1
ZOA
,
1
1
AOA
,
AOA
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
 
(7.6-13) 
 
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
k
n
k
n
Δ
⋅
−
=
−
−
−
−
−
1
1
AOA
,
1
ZOA
,
1
1
ZOA
,
ZOA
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
 
(7.6-14) 
with (
)
φ
θ
θ
,
ˆ
 and (
)
φ
θ
φ
,
ˆ
 being the spherical unit vectors defined in Equations (7.1-13) and (7.1-14). 
 
Procedure B: 
In procedure B, spatial or time evolution of the channel is obtained by generating channel realizations separately for all 
links to different Rx positions using Steps 1-12 of Subclause 7.5 together with the spatially consistent procedure of 
Subclause 7.6.3.1. In the case of mobility these positions may be a function of time along one or more Rx trajectories. 
Furthermore, to ensure that the spatial or time evolution of delays and angles are within reasonable limits, Steps 5, 6, 
and 7 in Subclause 7.5 should be replaced by the below procedure. 
Note: For implementation purposes, LSPs and SSPs may be interpolated within the coherence length or time of the 
respective parameter. 
 
Step 5: Generate cluster delays 
n
τ , with 
[
]
N
n
,1
∈
. 
N  delays are drawn randomly from a uniform distribution.  
 
(
)
lgDS
lgDS
10
2
,0
unif
~
σ
μ
τ
+
⋅
′n
 
(7.6-15) 
Normalise the delays by subtracting the minimum delay: 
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
. The autocorrelation distance for 
n
τ′  is 
lgDS
lgDS
10
2
σ
μ
+
⋅
c
. 
In the case of LOS, set the delay of the first cluster 
1
τ  to 0.  
Step 6: Generate N  arrival angles and departure angles for both azimuth and elevation using (7.6-16) instead of (7.5-9) 
and (7.5-14). 
 
(
)1,1
unif
10
2
~
lgASA
lgASA
AOA
,
−
⋅
′
+σ
μ
φn
 
(7.6-16) 
with 
[
]
N
n
,1
∈
. This step is repeated independently for AOD, AOA, ZOD, and ZOA with corresponding maximum 
angles for the uniform distribution. In case of LOS, set the angles of the first cluster (
AOA
,1φ′
, etc) to 0. 
The autocorrelation distances are 
lgDS
lgDS
10
2
σ
μ
+
⋅
c
 for AOD, and ZOD, while they are fixed to 50m for AOA, and 
ZOA. 
Offset angles etc are applied in the modified Step 7b below after cluster powers have been calculated. 
Step 7: Generate cluster powers 
nP  
Cluster powers are calculated assuming a single slope exponential power profile and Laplacian angular power profiles. 
The cluster powers are determined by 


---

## Page 57

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
56
3GPP TR 38.901 version 14.3.0 Release 14
7.6.4.1 
Blockage model A 
Model A adopts a stochastic method for capturing human and vehicular blocking.  
Step a: Determine the number of blockers. 
Multiple 2-dimensional (2D) angular blocking regions, in terms of centre angle, azimuth and elevation angular span are 
generated around the UT. There is one self-blocking region, and K = 4 non-self-blocking regions, where K  may be 
changed for certain scenarios (e.g., higher blocker density). Note that the self-blocking component of the model is 
important in capturing the effects of human body blocking.  
Step b: Generate the size and location of each blocker. 
For self-blocking, the blocking region in UT LCS is defined in terms of elevation and azimuth angles, (
sb'
θ
,
sb'φ
) and 
azimuth and elevation angular span (
sb
x , 
sb
y
). 
 
(
)
⎭
⎬
⎫
⎩
⎨
⎧
⎟
⎠
⎞
⎜
⎝
⎛
+
≤
≤
−
+
≤
≤
−
2
'
'
2
'
,
2
'
'
2
'
'
,'
sb
sb
sb
sb
sb
sb
sb
sb
x
x
y
y
φ
φ
φ
θ
θ
θ
φ
θ
 
(7.6-20) 
where the parameters are described in Table 7.6.4.1-1. 
Table 7.6.4.1-1: Self-blocking region parameters. 
 
sb
φ′  
sb
x
 
sb'
θ
 
sb
y
 
Portrait mode 
260o 
120o 
100o 
80o 
Landscape mode 
40o 
160o 
110o 
75o 
 
For non-self-blocking k = 1, …, 4, the blocking region in GCS is defined by 
 
(
)
⎭
⎬
⎫
⎩
⎨
⎧
⎟
⎠
⎞
⎜
⎝
⎛
+
≤
≤
−
+
≤
≤
−
2
2
,
2
2
,
k
k
k
k
k
k
k
k
x
x
y
y
φ
φ
φ
θ
θ
θ
φ
θ
 
(7.6-21) 
where the parameters are described in Table 7.6.4.1-2, as well as the distance r between the UT and the blocker. 
Table 7.6.4.1-2: Blocking region parameters. 
Blocker index (k = 1, …, 4) 
k
φ  
kx  
k
θ  
ky  
r 
 InH scenario 
Uniform in  
[0o, 360o] 
Uniform in  
[15o, 45o] 
90o 
Uniform in  
[5o, 15o] 
2 m 
UMi, UMa, RMa scenarios 
Uniform in  
[0o, 360o] 
Uniform in  
[5o, 15o] 
90o 
5o 
10 m 
 
Step c: Determine the attenuation of each cluster due to blockers. 
The attenuation of each cluster due to self-blocking corresponding to the centre angle pair (
sb'
θ
,
sb'φ
), is 30 dB provided 
that 
2
sb
sb
AOA
x
<
′
−
′
φ
φ
 and 
2
sb
sb
ZOA
y
<
′
−
′
θ
θ
. Otherwise, the attenuation is 0 dB. 
The attenuation of each cluster due to the non-self-blocking regions (k=1, …, 4) is given by 
 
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
Z
Z
A
A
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
 
(7.6-22) 
provided that 
k
k
x
<
−φ
φAOA
 and 
k
k
y
<
−θ
θZOA
. Otherwise, the attenuation is 0 dB. The terms in the above 
equation are given as  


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


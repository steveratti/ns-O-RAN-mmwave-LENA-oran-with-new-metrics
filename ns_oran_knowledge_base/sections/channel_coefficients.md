# Section: Channel Coefficients

> Extracted from 3GPP TR 38.901 — pages: [4, 5, 8, 9, 10, 12, 14, 31, 32, 33, 34, 35, 36, 37, 38, 39, 41, 42, 44, 45, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 60, 61, 62, 64, 67, 68, 69, 70, 71, 74, 76, 77, 78, 80, 81, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 94]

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

## Page 62

 
ETSI 
ETSI TR 138 901 V14.3.0 (2018-01)
61
3GPP TR 38.901 version 14.3.0 Release 14
Generate N delays from a single-sided exponential distribution with zero mean and standard deviation of 
0
DS
r
, 
according to 
(
)
n
n
X
r
ln
DS0
−
=
′
τ
 with 
(
)1
,0
unif
~
n
X
. 
Generate N AODs from a wrapped Gaussian distribution with zero mean and standard deviation of 
0
ASD
r
, according 
to 
(
)
(
)
n
n
Y
r
j
0
,
AOD
ASD
exp
arg
−
=
′
φ
 with 
(
)1
,0
~ N
Yn
. 
Generate N AOAs from a wrapped Gaussian distribution with zero mean and standard deviation of 
0
ASA
r
, according 
to 
(
)
(
)
n
n
Z
r
j
0
,
AOA
ASA
exp
arg
−
=
′
φ
 with 
(
)1
,0
~ N
Zn
. 
Generate N ZODs from a wrapped Laplacian distribution with zero mean and standard deviation of 
0
ZSD
r
, 
according to 
(
) (
)
(
)
(
)
2
5.0
2
1
ln
5.0
sgn
ZSD
exp
arg
0
,
ZOD
−
−
−
−
=
′
n
n
n
V
V
r
j
θ
 with 
(
)1
,0
unif
~
n
V
. 
Generate N ZOAs from a wrapped Laplacian distribution with zero mean and standard deviation of 
0
ZSA
r
, 
according to 
(
) (
)
(
)
(
)
2
5.0
2
1
ln
5.0
sgn
ZSA
exp
arg
0
,
ZOA
−
−
−
−
=
′
n
n
n
W
W
r
j
θ
 with 
(
)1
,0
unif
~
n
W
. 
r is a proportionality factor, r=1.5. The principal value of the arg function should be used, e.g. (-180,180). 
In case of LOS, set 
0
1 =
′
τ
, 
0
1,
AOD =
′
φ
, 
0
1,
AOA =
′
φ
, 
0
1,
ZOD =
′
θ
, and 
0
1,
ZOA =
′
θ
. 
Step 6': Generate cluster powers 
nP . 
Generate cluster powers as  
10
ZSA
,
ZOA
ZSD
,
ZOD
2
ASA
,
AOA
2
ASD
,
AOD
DS
10
2
2
2
2
exp
n
Q
n
n
n
n
n
n
g
g
g
g
g
P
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
′
−
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛′
−
⎟⎟
⎠
⎞
⎜⎜
⎝
⎛′
−
′
−
=
′
θ
θ
φ
φ
τ
 
(7.6.30a) 
where 
(
)
2
,0
~
ζ
N
Qn
 is the per cluster shadowing term in [dB] and  
 
(
)
0
0
DS
DS
DS
0
DS,
DS
max
⋅
⋅
−
⋅
=
r
r
g
 
(7.6.30b) 
 
(
)
(
)
0
2
2
0
ASD
ASD
ASD
0
,
ASD
ASD
max
⋅
⋅
−
⋅
=
r
r
g
 
(7.6.30c) 
 
(
)
(
)
0
2
2
0
ASA
ASA
ASA
0
,
ASA
ASA
max
⋅
⋅
−
⋅
=
r
r
g
 
(7.6.30d) 
 
(
)
0
0
ZSD
ZSD
ZSD
0
ZSD,
ZSD
max
⋅
⋅
−
⋅
=
r
r
g
 
(7.6.30e) 
 
(
)
0
0
ZSA
ZSA
ZSA
0
ZSA,
ZSA
max
⋅
⋅
−
⋅
=
r
r
g
 
(7.6.30f) 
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
 
(7.6.30g) 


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


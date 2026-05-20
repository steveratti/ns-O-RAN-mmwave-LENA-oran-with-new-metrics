# 3GPP TR 38.901 — Complete Formula & Equation Catalog

> Auto-extracted from ETSI TR 138 901 V14.3.0 (2018-01)
> **Total equations found:** 375

This file is structured for AI tools (Gemini Code Assist, Copilot) to read.
Each equation is tagged with its section, page, and a unique ID for cross-referencing.

---

## Quick Index

- [3 or greater indicates TSG approved document under change control.](#3_or_greater_indicates_tsg_approved_document_under_change_control_) — 15 equations
- [802.11 ad/ay Channel Models:](#802_11_ad/ay_channel_models:) — 219 equations
- [0.13 log 10 (1+ f c )+0.30](#0_13_log_10_(1+_f_c_)+0_30) — 15 equations
- [7.5 can be optionally used.](#7_5_can_be_optionally_used_) — 62 equations
- [38.900 V14.0.0 can be found in R1-1700990.](#38_900_v14_0_0_can_be_found_in_r1-1700990_) — 64 equations

---

## 3 or greater indicates TSG approved document under change control.

### `EQ-0001` — Page 8

```
F rx,u, θ
```

### `EQ-0002` — Page 8

```
F tx,s, θ
```

### `EQ-0003` — Page 8

```
μ lgASA
```

### `EQ-0004` — Page 9

```
μ lgASD
```

### `EQ-0005` — Page 9

```
μ lgDS
```

### `EQ-0006` — Page 9

```
μ lgZSA
```

### `EQ-0007` — Page 9

```
μ lgZSD
```

### `EQ-0008` — Page 9

```
σ lgASA
```

### `EQ-0009` — Page 9

```
σ lgASD
```

### `EQ-0010` — Page 9

```
σ lgDS
```

### `EQ-0011` — Page 9

```
σ lgZSA
```

### `EQ-0012` — Page 9

```
σ lgZSD
```

### `EQ-0013` — Page 9

```
φ′ ˆ
```

### `EQ-0014` — Page 9

```
θ ′ ˆ
```

### `EQ-0015` — Page 9

```
φ′ ˆ
```

---

## 802.11 ad/ay Channel Models:

### `EQ-0016` — Page 15

```
7.1.1. Figure 7.1.1 defines the zenith angle  θ   and the azimuth angle φ   in a Cartesian coordinate system. Note that
```

### `EQ-0017` — Page 15

```
points to the horizon. The field component in the direction of  θ ˆ  is given by
```

### `EQ-0018` — Page 15

```
and the field component in the direction of  φ ˆ  is given by
```

### `EQ-0019` — Page 15

```
system, where  n ˆ  is the given direction,  θ ˆ  and  φ ˆ are the spherical basis vectors
```

### `EQ-0020` — Page 16

```
A GCS with coordinates ( x ,  y ,  z ,  θ  ,  φ  ) and unit vectors ( θ ˆ ,  φ ˆ ) and an LCS with "primed" coordinates ( x' ,  y' ,  z' ,  '
```

### `EQ-0021` — Page 16

```
θ   ,  ' φ
```

### `EQ-0022` — Page 16

```
) and "primed" unit vectors (   ' ˆ θ   ,  ' ˆ φ   ) are defined with a common origins in Figures 7.1.3-1 and 7.1.3-2. Figure 7.1.3-1
```

### `EQ-0023` — Page 16

```
GCS given by the angles  α ,  β ,  γ . The set of angles  α ,  β ,  γ  can also be termed as the orientation of the array antenna with
```

### `EQ-0024` — Page 16

```
Note that the transformation from a LCS to a GCS depends only on the angles  α ,  β ,  γ . The angle  α  is called the bearing
```

### `EQ-0025` — Page 16

```
angle,  β  is called the downtilt angle and  γ  is called the slant angle.
```

### `EQ-0026` — Page 16

```
rotations:  α ,  β ,  γ .
```

### `EQ-0027` — Page 16

```
θ    and  ' φ    given by (7.1-7) and (7.1-8).
```

### `EQ-0028` — Page 17

```
the original x axis after the first rotation about z and the second rotation about  y &   . A first rotation of  α  about  z  sets the
```

### `EQ-0029` — Page 17

```
antenna bearing angle (i.e. the sector pointing direction for a BS antenna element). The second rotation of  β  about  y &
```

### `EQ-0030` — Page 17

```
sets the antenna downtilt angle. Finally, the third rotation of  γ  about  x &&    sets the antenna slant angle. The orientation of
```

### `EQ-0031` — Page 17

```
α ,  β  and  γ   respectively and in that order is defined as
```

### `EQ-0032` — Page 17

```
coordinates ( ρ =1,  θ ,  φ ), where  ρ  is the unit radius,  θ  is the zenith angle measured from the + z -axis, and  φ  is the azimuth
```

### `EQ-0033` — Page 17

```
are the Cartesian unit vectors. If this point represents a location in the GCS defined by  θ  and  φ , the corresponding
```

### `EQ-0034` — Page 17

```
, from which local angles  θ '  and  φ '  can be computed. The results are given in
```

### `EQ-0035` — Page 18

```
These formulae relate the spherical angles ( θ ,  φ ) of the GCS to the spherical angles ( θ ' ,  φ ' ) of the LCS given the rotation
```

### `EQ-0036` — Page 18

```
operation defined by the angles ( α ,  β ,  γ ).
```

### `EQ-0037` — Page 18

```
θ F ′
```

### `EQ-0038` — Page 18

```
φ F ′
```

### `EQ-0039` — Page 18

```
In this equation,  θ ˆ    and  φ ˆ    represent the spherical unit vectors of the GCS, and  θ ′ ˆ    and  φ ′ ˆ   are the representations in the
```

### `EQ-0040` — Page 18

```
Assuming an angular displacement of  ψ  between the two pairs of unit vectors, the rotation matrix of equation (7.1-9)
```

### `EQ-0041` — Page 18

```
The angle  ψ  can be computed in numerous ways from equation (7.1-10), with one such way approach being
```

### `EQ-0042` — Page 19

```
The angle  ψ  can be expressed as a function of mechanical orientation ( α ,  β ,  γ ) and spherical position ( θ ,  φ ), and is given
```

### `EQ-0043` — Page 19

```
LCS (with respect to the GCS) is such that the bearing angle  α =0, the downtilt angle  β  is non-zero and the slant angle
```

### `EQ-0044` — Page 19

```
γ =0. In other words the  y' -axis of the LCS is parallel to the  y -axis of the GCS. Considering a BS antenna element the  x -
```

### `EQ-0045` — Page 19

```
This transformation relates the spherical angles ( θ   , φ  ) in the global coordinate system to spherical angles (   '
```

### `EQ-0046` — Page 19

```
θ   ,   ' φ   ) in
```

### `EQ-0047` — Page 19

```
where  β   is the mechanical tilt angle around the  y -axis as defined in Figure 7.1.4. Note that the equations (7.1-7), (7.1-
```

### `EQ-0048` — Page 19

```
8) reduce to equations (7.1-18), (7.1-19) if both  α  and  γ  are zero.
```

### `EQ-0049` — Page 20

```
θ    and  ' φ   given by (7.1-18) and (7.1-19).
```

### `EQ-0050` — Page 20

```
' ˆ φ
```

### `EQ-0051` — Page 20

```
' ˆ θ
```

### `EQ-0052` — Page 20

```
' ˆ φ
```

### `EQ-0053` — Page 20

```
' ˆ θ
```

### `EQ-0054` — Page 20

```
For a mechanical tilt angle  β  , the global coordinate system field components
```

### `EQ-0055` — Page 20

```
θ F ′
```

### `EQ-0056` — Page 20

```
φ F ′
```

### `EQ-0057` — Page 20

```
θ    and  ' φ    are defined as in (7.1-18) and (7.1-19), and  ψ    is defined as:
```

### `EQ-0058` — Page 20

```
Note that the equation (7.1-15) is reduced to equation (7.1-23) if both  α  and  γ  are zero.
```

### `EQ-0059` — Page 20

```
=  90
```

### `EQ-0060` — Page 21

```
per site (ISD = 200m)
```

### `EQ-0061` — Page 21

```
sectors per site (ISD = 500m)
```

### `EQ-0062` — Page 22

```
Hexagonal grid, 19 Macro sites, 3sectors per site, ISD = 1732m or 5000m
```

### `EQ-0063` — Page 23

```
The antenna panel is either single polarized ( P  =1) or dual polarized ( P  =2).
```

### `EQ-0064` — Page 23

```
where  m = 1, …, M ,
```

### `EQ-0065` — Page 23

```
perpendicular to the array).  λ    denotes the wavelength and
```

### `EQ-0066` — Page 24

```
elements. Then the antenna element field components in  θ′  and  φ′   direction are given by
```

### `EQ-0067` — Page 24

```
φ ′′
```

### `EQ-0068` — Page 24

```
θ ′′
```

### `EQ-0069` — Page 24

```
θ′ ˆ
```

### `EQ-0070` — Page 24

```
φ′ ˆ
```

### `EQ-0071` — Page 24

```
θ ′′
```

### `EQ-0072` — Page 24

```
φ ′′
```

### `EQ-0073` — Page 27

```
SF   =
```

### `EQ-0074` — Page 27

```
SF   =
```

### `EQ-0075` — Page 27

```
BS   =
```

### `EQ-0076` — Page 27

```
UT   =
```

### `EQ-0077` — Page 27

```
h = avg. building height
```

### `EQ-0078` — Page 27

```
W = avg. street width
```

### `EQ-0079` — Page 27

```
BS   ≤
```

### `EQ-0080` — Page 27

```
UT   ≤
```

### `EQ-0081` — Page 27

```
2D   ≤
```

### `EQ-0082` — Page 27

```
SF   =
```

### `EQ-0083` — Page 27

```
SF   =
```

### `EQ-0084` — Page 27

```
UT   ≤
```

### `EQ-0085` — Page 27

```
BS   =
```

### `EQ-0086` — Page 27

```
2D   ≤
```

### `EQ-0087` — Page 27

```
SF   =
```

### `EQ-0088` — Page 27

```
UT   ≤
```

### `EQ-0089` — Page 27

```
BS   =
```

### `EQ-0090` — Page 27

```
SF   =
```

### `EQ-0091` — Page 27

```
SF   =
```

### `EQ-0092` — Page 27

```
UT   ≤
```

### `EQ-0093` — Page 27

```
BS   =
```

### `EQ-0094` — Page 28

```
2D   ≤
```

### `EQ-0095` — Page 28

```
SF   =
```

### `EQ-0096` — Page 28

```
UT   ≤
```

### `EQ-0097` — Page 28

```
BS   =
```

### `EQ-0098` — Page 28

```
SF   =
```

### `EQ-0099` — Page 28

```
SF   =
```

### `EQ-0100` — Page 28

```
3D   ≤
```

### `EQ-0101` — Page 28

```
SF   =
```

### `EQ-0102` — Page 28

```
3D   ≤
```

### `EQ-0103` — Page 28

```
SF   =
```

### `EQ-0104` — Page 28

```
3D   ≤
```

### `EQ-0105` — Page 28

```
Breakpoint distance  d ' BP  = 4  h ' BS   h ' UT   f c / c , where  f c  is the centre frequency in Hz,  c  = 3.0 × 10 8  m/s is the
```

### `EQ-0106` — Page 28

```
respectively. The effective antenna heights  h ' BS  and  h ' UT  are computed as follows:  h ' BS  =  h BS  –  h E ,  h ' UT  =  h UT  –  h E ,
```

### `EQ-0107` — Page 28

```
where  h BS  and  h UT  are the actual antenna heights, and h E  is the effective environment height. For UMi  h E  = 1.0m.
```

### `EQ-0108` — Page 28

```
For UMa  h E =1m with a probability equal to 1/(1+C( d 2D ,  h UT )) and chosen from a discrete uniform distribution
```

### `EQ-0109` — Page 28

```
The applicable frequency range of the PL formula in this table is 0.5 <  f c  <  f H  GHz, where  f H  = 30 GHz for RMa
```

### `EQ-0110` — Page 28

```
and  f H  = 100 GHz for all the other scenarios. It is noted that RMa pathloss model for >7 GHz is validated based
```

### `EQ-0111` — Page 28

```
UMa NLOS pathloss is from TR36.873 with simplified format and PL UMa-LOS  = Pathloss of UMa LOS outdoor
```

### `EQ-0112` — Page 28

```
PL UMi-LOS  = Pathloss of UMi-Street Canyon LOS outdoor scenario.
```

### `EQ-0113` — Page 28

```
Break point distance  d BP  = 2 π   h BS   h UT   f c / c , where  f c  is the centre frequency in Hz,  c  = 3.0  ×  10 8  m/s is the
```

### `EQ-0114` — Page 29

```
building, and  σ P  is the standard deviation for the penetration loss.
```

### `EQ-0115` — Page 30

```
PL    and  σ P  for two O2I penetration loss models. The O2I penetration is UT-specifically
```

### `EQ-0116` — Page 30

```
σ P  in [dB]
```

### `EQ-0117` — Page 31

```
μ , σ
```

### `EQ-0118` — Page 31

```
PL    is the basic outdoor path loss given in Subclause 7.4.1.  μ  = 9, and  σ P  = 5. The car penetration loss shall be
```

### `EQ-0119` — Page 31

```
UT-specifically generated. Optionally, for metallized car windows,  μ  = 20 can be used. The O2I car penetration loss
```

### `EQ-0120` — Page 31

```
Gaussian distribution with zero mean and standard deviation. Due to the slow fading process versus distance  Δ x
```

### `EQ-0121` — Page 31

```
( Δ x  is in the horizontal plane), adjacent fading values are correlated. Its normalized autocorrelation function  R ( Δ x ) can
```

### `EQ-0122` — Page 32

```
angle  ϕ .  θ = 0°  points to zenith and  θ = +90°  points to the horizon.
```

### `EQ-0123` — Page 32

```
The spherical basis vectors  θ ˆ    and  φ ˆ  shown above are defined based on the direction of propagation
```

### `EQ-0124` — Page 33

```
θ LOS,ZOD
```

### `EQ-0125` — Page 33

```
θ LOS,ZOA
```

### `EQ-0126` — Page 33

```
θ n,ZOA
```

### `EQ-0127` — Page 33

```
θ n,ZOD
```

### `EQ-0128` — Page 33

```
θ n,m,ZOA
```

### `EQ-0129` — Page 33

```
θ n,m,ZOD
```

### `EQ-0130` — Page 33

```
Receive antenna element  u  field pattern in the direction of the spherical basis vector  θ ˆ
```

### `EQ-0131` — Page 33

```
F rx,u, θ
```

### `EQ-0132` — Page 33

```
Receive antenna element  u  field pattern in the direction of the spherical basis vector  φ ˆ
```

### `EQ-0133` — Page 33

```
Transmit antenna element  s  field pattern in the direction of the spherical basis vector  θ ˆ
```

### `EQ-0134` — Page 33

```
F tx,s, θ
```

### `EQ-0135` — Page 33

```
Transmit antenna element  s  field pattern in the direction of the spherical basis vector  φ ˆ
```

### `EQ-0136` — Page 33

```
system and define zenith angle  θ , azimuth angle  ϕ , and spherical basis vectors  θ ˆ   ,  φ ˆ  as shown in Figure 7.3-2.
```

### `EQ-0137` — Page 33

```
c) Give 3D locations of BS and UT, and determine LOS AOD ( ϕ LOS,AOD ), LOS ZOD ( θ LOS,ZOD ), LOS AOA
```

### `EQ-0138` — Page 33

```
( ϕ LOS,AOA ), and LOS ZOA ( θ LOS,ZOA ) of each BS and UT in the global coordinate system
```

### `EQ-0139` — Page 33

```
by three angles  Ω BS, α  (BS bearing angle),  Ω BS, β  (BS downtilt angle) and  Ω BS, γ  (BS slant angle). UT array
```

### `EQ-0140` — Page 33

```
orientation is defined by three angles  Ω UT, α  (UT bearing angle),  Ω UT, β  (UT downtilt angle) and  Ω UT, γ  (UT slant
```

### `EQ-0141` — Page 34

```
Cholesky decomposition and the following order of the large scale parameter vector:  s M  = [ s SF , s K,  s DS , s ASD , s ASA,  s ZSD,
```

### `EQ-0142` — Page 34

```
Limit random RMS azimuth arrival and azimuth departure spread values to 104 degrees, i.e., ASA= min(ASA, 104 ° ),
```

### `EQ-0143` — Page 34

```
ASD   = min(ASD, 104 ° ). Limit random RMS zenith arrival and zenith departure spread values to 52 degrees, i.e., ZSA   =
```

### `EQ-0144` — Page 34

```
min(ZSA, 52 ° ), ZSD   = min(ZSD, 52 ° ).
```

### `EQ-0145` — Page 34

```
τ   .
```

### `EQ-0146` — Page 34

```
Where  r τ  is the delay distribution proportionality factor,  X n  ~ uniform(0,1), and cluster index  n  = 1,…, N . With uniform
```

### `EQ-0147` — Page 34

```
τ′    are drawn from the corresponding range. Normalise the delays by subtracting the
```

### `EQ-0148` — Page 35

```
where  δ (.) is Dirac's delta function and  K R  is the Ricean  K -factor as generated in Step 4 converted to linear scale. These
```

### `EQ-0149` — Page 36

```
Finally add offset angles  α m   from Table 7.5-3 to the cluster angles
```

### `EQ-0150` — Page 36

```
Basis vector of offset angles  α m
```

### `EQ-0151` — Page 36

```
± 0.0447
```

### `EQ-0152` — Page 36

```
± 0.1413
```

### `EQ-0153` — Page 36

```
± 0.2492
```

### `EQ-0154` — Page 36

```
± 0.3715
```

### `EQ-0155` — Page 36

```
± 0.5129
```

### `EQ-0156` — Page 36

```
± 0.6797
```

### `EQ-0157` — Page 36

```
± 0.8844
```

### `EQ-0158` — Page 36

```
± 1.1481
```

### `EQ-0159` — Page 36

```
± 1.5195
```

### `EQ-0160` — Page 36

```
± 2.1551
```

### `EQ-0161` — Page 36

```
=  90
```

### `EQ-0162` — Page 36

```
In the LOS case,  substitute (7.5-16) by (7.5-17) to enforce the first cluster to the LOS direction  θ LOS,ZOA
```

### `EQ-0163` — Page 37

```
Finally add offset angles  α m   from Table 7.5-3 to the cluster angles
```

### `EQ-0164` — Page 37

```
Couple randomly AOD angles  φ n,m,AOD  to AOA angles  φ n,m,AOA  within a cluster  n , or within a sub-cluster in the case of
```

### `EQ-0165` — Page 37

```
using the same procedure. Couple randomly AOD angles  φ n,m,AOD  with ZOD angles
```

### `EQ-0166` — Page 37

```
combinations ( θθ ,  θϕ ,   ϕθ ,   ϕϕ ). The distribution for initial phases is uniform within (- π,π ).
```

### `EQ-0167` — Page 38

```
For the N – 2 weakest clusters , say  n  = 3, 4,…,  N , the channel coefficients are given by:
```

### `EQ-0168` — Page 38

```
where  F rx,u, θ  and  F rx,u, ϕ  are the field patterns of receive antenna element  u  according to (7.1-11) and in the direction of
```

### `EQ-0169` — Page 38

```
respectively,  F tx,s, θ  and  F tx,s, ϕ  are the field patterns of transmit antenna element  s  in
```

### `EQ-0170` — Page 38

```
spherical unit vector with azimuth arrival angle  ϕ n,m,AOA  and elevation arrival angle  θ n,m,ZOA , given by
```

### `EQ-0171` — Page 38

```
angle  ϕ n,m,AOD  and elevation departure angle  θ n,m,ZOD , given by
```

### `EQ-0172` — Page 38

```
linear scale, and  λ 0  is the wavelength of the carrier frequency. If polarisation is not considered, the 2x2 polarisation
```

### `EQ-0173` — Page 38

```
speed  v , travel azimuth angle  ϕ v , elevation angle  θ v  and is given by
```

### `EQ-0174` — Page 38

```
For the two strongest clusters , say  n  = 1 and 2, rays are spread in delay to three sub-clusters (per cluster), with fixed
```

### `EQ-0175` — Page 39

```
where  δ ( . ) is the Dirac's delta function and  K R  is the Ricean K-factor as generated in Step 4 converted to linear scale.
```

### `EQ-0176` — Page 41

```
lgDS=log 10 (DS/1s)
```

### `EQ-0177` — Page 41

```
μ lgDS
```

### `EQ-0178` — Page 41

```
σ lgDS
```

### `EQ-0179` — Page 41

```
lgASD=log 10 (ASD/1 ° )
```

### `EQ-0180` — Page 41

```
μ lgASD
```

### `EQ-0181` — Page 41

```
σ lgASD
```

### `EQ-0182` — Page 41

```
lgASA=log 10 (ASA/1 ° )
```

### `EQ-0183` — Page 41

```
μ lgASA
```

### `EQ-0184` — Page 41

```
σ lgASA
```

### `EQ-0185` — Page 41

```
lgZSA=log 10 (ZSA/1 ° )
```

### `EQ-0186` — Page 41

```
μ lgZSA
```

### `EQ-0187` — Page 41

```
σ lgZSA
```

### `EQ-0188` — Page 41

```
σ SF
```

### `EQ-0189` — Page 41

```
Delay scaling parameter  r τ
```

### `EQ-0190` — Page 41

```
μ XPR
```

### `EQ-0191` — Page 41

```
σ XPR
```

### `EQ-0192` — Page 42

```
Per cluster shadowing std  ζ  [dB]
```

### `EQ-0193` — Page 42

```
NOTE 1:  DS  = rms delay spread,  ASD  = rms azimuth spread of departure angles,  ASA  = rms azimuth spread of arrival angles,  ZSD  = rms zenith spread of departure angles,
```

### `EQ-0194` — Page 42

```
ZSA  = rms zenith spread of arrival angles,  SF  = shadow fading, and  K  = Ricean K-factor.
```

### `EQ-0195` — Page 42

```
NOTE 4: The following notation for mean ( μ lgX =mean{log 10 (X) }) and standard deviation ( σ lgX =std{log 10 (X) }) is used for logarithmized parameters X.
```

### `EQ-0196` — Page 42

```
NOTE 6: For UMa and frequencies below 6 GHz, use  f c  = 6 when determining the values of the frequency-dependent LSP values
```

### `EQ-0197` — Page 42

```
NOTE 7: For UMi and frequencies below 2 GHz, use  f c  = 2 when determining the values of the frequency-dependent LSP values
```

### `EQ-0198` — Page 44

```
lgDS=log 10 (DS/1s)
```

### `EQ-0199` — Page 44

```
μ lgDS
```

### `EQ-0200` — Page 44

```
σ lgDS
```

### `EQ-0201` — Page 44

```
lgASD=log 10 (ASD/1 ° )
```

### `EQ-0202` — Page 44

```
μ lgASD
```

### `EQ-0203` — Page 44

```
σ lgASD
```

### `EQ-0204` — Page 44

```
lgASA=log 10 (ASA/1 ° )
```

### `EQ-0205` — Page 44

```
μ lgASA
```

### `EQ-0206` — Page 44

```
σ lgASA
```

### `EQ-0207` — Page 44

```
lgZSA=log 10 (ZSA/1 ° )
```

### `EQ-0208` — Page 44

```
μ lgZSA
```

### `EQ-0209` — Page 44

```
σ lgZSA
```

### `EQ-0210` — Page 44

```
σ SF
```

### `EQ-0211` — Page 44

```
Delay scaling parameter  r τ
```

### `EQ-0212` — Page 44

```
μ XPR
```

### `EQ-0213` — Page 44

```
σ XPR
```

### `EQ-0214` — Page 45

```
Per cluster shadowing std  ζ  [dB]
```

### `EQ-0215` — Page 45

```
NOTE 1:  DS  = rms delay spread,  ASD  = rms azimuth spread of departure angles,  ASA  = rms azimuth spread of arrival angles,  ZSD  = rms zenith spread of departure angles,  ZSA  =
```

### `EQ-0216` — Page 45

```
rms zenith spread of arrival angles,  SF  = shadow fading, and  K  = Ricean K-factor.
```

### `EQ-0217` — Page 45

```
NOTE 3: The following notation for mean ( μ lgX =mean{log 10 (X) }) and standard deviation ( σ lgX =std{log 10 (X) }) is used for logarithmized parameters X.
```

### `EQ-0218` — Page 45

```
NOTE 6: For InH and frequencies below 6 GHz, use  f c  = 6 when determining the values of the frequency-dependent LSP values
```

### `EQ-0219` — Page 46

```
lgZSD=log 10 (ZSD/1 ° )
```

### `EQ-0220` — Page 46

```
μ lgZSD
```

### `EQ-0221` — Page 46

```
σ lgZSD
```

### `EQ-0222` — Page 46

```
a ( f c ) = 0.208log 10 ( f c )- 0.782;
```

### `EQ-0223` — Page 46

```
b ( f c ) = 25;
```

### `EQ-0224` — Page 46

```
c ( f c ) = -0.13log 10 ( f c )+2.03;
```

### `EQ-0225` — Page 46

```
e ( f c ) = 7.66log 10 ( f c )-5.96.
```

### `EQ-0226` — Page 46

```
lgZSD=log 10 (ZSD/1 ° )
```

### `EQ-0227` — Page 46

```
μ lgZSD
```

### `EQ-0228` — Page 46

```
σ lgZSD
```

### `EQ-0229` — Page 46

```
lgZSD=log 10 (ZSD/1 ° )
```

### `EQ-0230` — Page 46

```
μ lgZSD
```

### `EQ-0231` — Page 46

```
σ lgZSD
```

### `EQ-0232` — Page 46

```
lgZSD=log 10 (ZSD/1 ° )
```

### `EQ-0233` — Page 46

```
μ lgZSD
```

### `EQ-0234` — Page 46

```
σ lgZSD
```

---

## 0.13 log 10 (1+ f c )+0.30

### `EQ-0235` — Page 46

```
NOTE 3: The following notation for mean ( μ lgX =mean{log 10 (X) }) and standard deviation ( σ lgX =std{log 10 (X) }) is
```

### `EQ-0236` — Page 46

```
NOTE 4: For frequencies below 6 GHz, use  f c  = 6 when determining the values of the frequency-dependent ZSD
```

### `EQ-0237` — Page 47

```
α ( f c ) is frequency dependent oxygen loss [dB/km] characterized in Table 7.6.1-1;
```

### `EQ-0238` — Page 47

```
τ n  is the  n -th cluster delay [s] in Step 11 in Subclause 7.5;
```

### `EQ-0239` — Page 47

```
τ ∆  is 0 in the LOS case and min(
```

### `EQ-0240` — Page 47

```
τ′  ) otherwise, where min(
```

### `EQ-0241` — Page 47

```
τ′  ) is the minimum delay in Step 5.
```

### `EQ-0242` — Page 47

```
For centre frequencies not specified in this table, the frequency dependent oxygen loss  α ( f c ) is obtained from a linear
```

### `EQ-0243` — Page 47

```
Table 7.6.1-1 Frequency dependent oxygen loss  α ( f ) [dB/km]
```

### `EQ-0244` — Page 47

```
α (f) in [dB/km]
```

### `EQ-0245` — Page 47

```
oxygen absorption loss to the cluster's frequency-domain channel response for frequency  f c  +  Δ f  within the considered
```

### `EQ-0246` — Page 47

```
bandwidth. The oxygen loss, OL n ( f c +  Δ f ) for cluster  n  at frequency  f c +  Δ f  is modelled as:
```

### `EQ-0247` — Page 47

```
τ  Δ
```

### `EQ-0248` — Page 47

```
α ( f c +  Δ f ) is the oxygen loss (dB/km) at frequency  f c +  Δ f  characterized in Table 7.6.1-1. Note that  Δ f  is in [-B/2,
```

### `EQ-0249` — Page 48

```
m  in cluster  n  for a link between Rx antenna  u  and Tx antenna  s  at delay  τ    at time  t  is given by:
```

---

## 7.5 can be optionally used.

### `EQ-0250` — Page 48

```
1. The offset angles  α m  in (7.5-13), (7.5-18) and (7.5-20) are generated independently per cluster and ray using:
```

### `EQ-0251` — Page 48

```
τ ′′
```

### `EQ-0252` — Page 48

```
for  m  = 1,…, M , where
```

### `EQ-0253` — Page 49

```
are the cluster spreads in degrees, and  λ    is the wavelength.
```

### `EQ-0254` — Page 50

```
⋅Δ   <
```

### `EQ-0255` — Page 51

```
τ′   are the delays from Equation (7.5-1).
```

### `EQ-0256` — Page 51

```
=  ⎢
```

### `EQ-0257` — Page 52

```
τ   , with
```

### `EQ-0258` — Page 52

```
τ′   is
```

### `EQ-0259` — Page 52

```
τ    to 0.
```

### `EQ-0260` — Page 52

```
,1 φ′
```

### `EQ-0261` — Page 53

```
where  δ (.) is Dirac's delta function.
```

### `EQ-0262` — Page 54

```
in Subclause 7.4.3, the penetration loss deviation  σ p  represents variations within and between buildings of the same
```

### `EQ-0263` — Page 57

```
generated around the UT. There is one self-blocking region, and  K  = 4 non-self-blocking regions, where  K   may be
```

### `EQ-0264` — Page 57

```
sb ' φ
```

### `EQ-0265` — Page 57

```
For non-self-blocking  k  = 1, …, 4, the blocking region in GCS is defined by
```

### `EQ-0266` — Page 57

```
Blocker index ( k  = 1, …, 4)
```

### `EQ-0267` — Page 57

```
sb ' φ
```

### `EQ-0268` — Page 57

```
The attenuation of each cluster due to the non-self-blocking regions ( k =1, …, 4) is given by
```

### `EQ-0269` — Page 57

```
φ AOA
```

### `EQ-0270` — Page 57

```
θ ZOA
```

### `EQ-0271` — Page 58

```
,  λ    is the wavelength. The appropriate signs (  ±   )within the
```

### `EQ-0272` — Page 58

```
θ  ZOA
```

### `EQ-0273` — Page 58

```
φ AOA
```

### `EQ-0274` — Page 58

```
Δ   ,
```

### `EQ-0275` — Page 59

```
corr   =
```

### `EQ-0276` — Page 59

```
sb ' φ
```

### `EQ-0277` — Page 59

```
Cartesian: w=0.3m; h=1.7m
```

### `EQ-0278` — Page 59

```
Cartesian: w=4.8m; h=1.4m
```

### `EQ-0279` — Page 60

```
where  λ    is the wave length. As shown in Figure 7.6.4.2-2,
```

### `EQ-0280` — Page 61

```
drawn from a Gaussian distribution: x ~ N(0,1). Then the delay spread at frequency f is DS(f)= 10^( μ lgDS (f) +
```

### `EQ-0281` — Page 61

```
σ lgDS (f) ⋅ x), where the same value of x is used for all frequencies. A corresponding procedure applies to each of
```

### `EQ-0282` — Page 61

```
τ′   and angles
```

### `EQ-0283` — Page 62

```
r  is a proportionality factor, r=1.5. The principal value of the arg function should be used, e.g. (-180,180).
```

### `EQ-0284` — Page 62

```
AOD   =
```

### `EQ-0285` — Page 62

```
AOA   =
```

### `EQ-0286` — Page 62

```
ZOD   =
```

### `EQ-0287` — Page 62

```
ZOA   =
```

### `EQ-0288` — Page 63

```
τ    and angles
```

### `EQ-0289` — Page 65

```
ε    is given by 8.854187817... × 10 −12  F·m −1 .
```

### `EQ-0290` — Page 68

```
Where  φ n, AOA  is the cluster AOA and  c ASA  is the cluster-wise rms azimuth spread of arrival angles (cluster ASA) in
```

### `EQ-0291` — Page 68

```
Tables 7.7.1.1 – 7.7.1.5 below, and  α m  denotes the ray offset angles within a cluster given by Table 7.5-3. If angular
```

### `EQ-0292` — Page 71

```
f  D   =
```

### `EQ-0293` — Page 71

```
distribution. For those taps the Doppler spectrum additionally contains a peak at the Doppler shift  f S  = 0.7  f D  with an
```

### `EQ-0294` — Page 73

```
The first tap follows a Ricean distribution with a K-factor of K 1  = 13.3 dB and a mean power of 0dB.
```

### `EQ-0295` — Page 74

```
The first tap follows a Ricean distribution with a K-factor of K 1  = 22 dB and a mean power of 0dB.
```

### `EQ-0296` — Page 76

```
p   φ
```

### `EQ-0297` — Page 76

```
θ   ,
```

### `EQ-0298` — Page 76

```
i  =
```

### `EQ-0299` — Page 77

```
Other correlation parameters  α ,  β ,  γ  than those specified in 3GPP TS36.101/104 [15][16] and extensions to
```

### `EQ-0300` — Page 77

```
larger antenna arrays can be considered. For typical scenarios,  α  and  β  will be in the range 0-1
```

### `EQ-0301` — Page 78

```
2) Divide the delays by that value to obtain DS = 1.
```

### `EQ-0302` — Page 78

```
M g  = N g  = 1; (M,N,P) = (10, 1, 1), d V  = 0.5 λ
```

### `EQ-0303` — Page 79

```
Unspecified parameters in Table 7.8-2 are the same as those in Table 7.8-1. When P=2, X-pol (+/-45 degree) is used for
```

### `EQ-0304` — Page 79

```
Config 1: M = 4,N = 4,P = 2, M g  = 1, N g  = 2, d H  = d V  = 0.5 λ , d H,g  = d V,g  = 2.5 λ  … calibration
```

### `EQ-0305` — Page 79

```
Config 2: M g  = N g  = 1, M = N = 2, P = 1 … calibration metrics 1), 2), 4) are calibrated
```

### `EQ-0306` — Page 79

```
M g  = N g  = 1, M = N = 1, P = 2
```

### `EQ-0307` — Page 79

```
Ω UT, α    uniformly distributed on [0,360] degree,  Ω UT, β   = 90 degree,  Ω UT, γ   = 0 degree
```

### `EQ-0308` — Page 79

```
CDF of largest (1 st ) PRB singular values (serving cell) at t=0 plotted in 10*log10 scale.
```

### `EQ-0309` — Page 79

```
CDF of smallest (2 nd ) PRB singular values (serving cell) at t=0 plotted in 10*log10 scale.
```

### `EQ-0310` — Page 79

```
(serving cell) at t=0 plotted in 10*log10 scale.
```

### `EQ-0311` — Page 79

```
these tables are the same as those in Tables 7.8-1 and 7.8-2. When P=2, X-pol (+/-45 degree) is used for BS antenna
```

---

## 38.900 V14.0.0 can be found in R1-1700990.

### `EQ-0312` — Page 80

```
M = 4, N = 4, P = 2, M g  = 1, N g  = 2, d H  = d V  = 0.5 λ , d H,g  = d V,g  = 2.5 λ
```

### `EQ-0313` — Page 80

```
M = 8, N = 8, P = 2, M g  = 1, N g  = 4, d H  = d V  = 0.5 λ , d H,g  = d V,g  = 4 λ
```

### `EQ-0314` — Page 80

```
N MPC  = 40
```

### `EQ-0315` — Page 80

```
3) CDF of largest (1 st ) PRB singular values (serving cell) at t=0 plotted in 10*log10 scale
```

### `EQ-0316` — Page 81

```
M = 4, N = 4, P = 2, M g  = 1, N g  = 2, d H  = d V  = 0.5 λ , d H,g  = d V,g  = 2.5 λ
```

### `EQ-0317` — Page 82

```
M = 4, N = 4, P = 2, M g  = 1, N g  = 2, d H  = d V  = 0.5 λ , d H,g  = d V,g  = 2.5 λ
```

### `EQ-0318` — Page 82

```
Drop a blocking screen of size h=10m, w = 2m in (80,10,1.5)
```

### `EQ-0319` — Page 83

```
a) Choose scenario. Choose a global coordinate system and define zenith angle  θ , azimuth angle  ϕ , and spherical
```

### `EQ-0320` — Page 83

```
basis vectors  θ ˆ ,  φ ˆ  as shown in Figure 7.5-2.
```

### `EQ-0321` — Page 83

```
b) Give 3D locations of BS and UT, and calculate LOS AOD ( ϕ LOS,AOD ), LOS ZOD ( θ LOS,ZOD ), LOS AOA ( ϕ LOS,AOA ),
```

### `EQ-0322` — Page 83

```
LOS ZOA ( θ LOS,ZOA ) of each BS and UT in the global coordinate system
```

### `EQ-0323` — Page 83

```
by three angles  Ω BS, α  (BS bearing angle),  Ω BS, β  (BS downtilt angle) and  Ω BS, γ  (BS slant angle). UT array
```

### `EQ-0324` — Page 83

```
orientation is defined by three angles  Ω UT, α  (UT bearing angle),  Ω UT, β  (UT downtilt angle) and  Ω UT, γ  (UT slant
```

### `EQ-0325` — Page 84

```
B  =
```

### `EQ-0326` — Page 84

```
k  ≤
```

### `EQ-0327` — Page 85

```
l τ′    to
```

### `EQ-0328` — Page 85

```
= 0.
```

### `EQ-0329` — Page 85

```
=0 for a pair of link ends, the channel gain for this pair of link ends is assumed to be zero and the
```

### `EQ-0330` — Page 85

```
the Cholesky decomposition and the following order of the large scale parameter vector:  s M  = [ s K,  s DS , s ASD , s ASA,
```

### `EQ-0331` — Page 85

```
s ZSD,  s ZSA ] T . Limit random RMS azimuth arrival and azimuth departure spread values to 104 degrees, i.e., ASA=
```

### `EQ-0332` — Page 85

```
min(ASA   ,104 ° ), ASD   = min(ASD   ,104 ° ). Limit random RMS zenith arrival and zenith departure spread values
```

### `EQ-0333` — Page 85

```
to 52 degrees, i.e., ZSA   = min(ZSA,52 ° ), ZSD   = min(ZSD,52 ° ). For the parameter selection from Table 7.5-6,
```

### `EQ-0334` — Page 85

```
,  X n  ~ uniform(0,1), and cluster index  n  = 0,…,
```

### `EQ-0335` — Page 85

```
, where  r τ  is the delay distribution proportionality factor given
```

### `EQ-0336` — Page 86

```
The  n -th random cluster is removed if  n=0  or
```

### `EQ-0337` — Page 86

```
for any of  1 ≤ l RT ≤ L RT , where  τ th  is given by
```

### `EQ-0338` — Page 86

```
τ th . For example, set
```

### `EQ-0339` — Page 86

```
for  1 ≤ n ≤ L RC  as the delays of the  L RC  random clusters that remain after the cluster removal.
```

### `EQ-0340` — Page 86

```
for  1 ≤ i ≤ L RC ) for random clusters.
```

### `EQ-0341` — Page 86

```
for  1 ≤ i ≤ L RC ) of random clusters and virtual powers (denoted as
```

### `EQ-0342` — Page 86

```
for  1 ≤ j ≤ L RT ) of deterministic clusters are calculated as following.
```

### `EQ-0343` — Page 86

```
where  Ζ i,RC  and  Ζ j,RT  are the per cluster shadowing terms in [dB] and meet distribution of  N(0,  ζ 2
```

### `EQ-0344` — Page 86

```
In the case of LOS condition ,  A=K R  with  K R  being the Ricean  K -factor obtained in Step 4 and converted to linear
```

### `EQ-0345` — Page 86

```
scale; otherwise,  A=0 . The real power (including effects of pathloss) per random cluster in  k -th frequency bin is
```

### `EQ-0346` — Page 87

```
for  1 ≤ i ≤ L RC  and
```

### `EQ-0347` — Page 87

```
k   ≤
```

### `EQ-0348` — Page 87

```
The generation of AOD  ( φ n,AOD ) follows a procedure similar to AOA as described above.
```

### `EQ-0349` — Page 88

```
} for all  1 ≤ j ≤ L RT  and  1 ≤ i ≤ L RC . Then, simply put the remaining deterministic clusters and random
```

### `EQ-0350` — Page 88

```
Denote  M  as the number of rays per cluster, where  M=1  if the cluster corresponds to n=1 in the LOS case,
```

### `EQ-0351` — Page 89

```
,   =
```

### `EQ-0352` — Page 89

```
for  m  = 1,…, M .
```

### `EQ-0353` — Page 89

```
angle  α m   is given in Table 7.5-3.
```

### `EQ-0354` — Page 89

```
The generation of AOD ( φ n,m,AOD ) follows a procedure similar to AOA as described above.
```

### `EQ-0355` — Page 89

```
is the cluster-wise rms spread of ZOA (cluster ZOA) in Table 7.5-6, and offset angle  α m   is given in
```

### `EQ-0356` — Page 89

```
τ ′′
```

### `EQ-0357` — Page 89

```
τ ′′
```

### `EQ-0358` — Page 89

```
for  m  = 1,…, M , where
```

### `EQ-0359` — Page 90

```
Couple randomly AOD angles  φ n,m,AOD  to AOA angles  φ n,m,AOA  within a cluster  n . Couple randomly ZOD angles
```

### `EQ-0360` — Page 90

```
using the same procedure. Couple randomly AOD angles  φ n,m,AOD  with
```

### `EQ-0361` — Page 90

```
for  m  = 1,…, M .
```

### `EQ-0362` — Page 90

```
m  = 1,…, M , where
```

### `EQ-0363` — Page 91

```
polarisation combinations ( θθ ,  θϕ ,   ϕθ ,   ϕϕ ). The distribution for initial phases is uniform within (- π,π ).
```

### `EQ-0364` — Page 91

```
for both  θθ  and  ϕϕ  polarisations, where  d 3D  is
```

### `EQ-0365` — Page 91

```
the 3D distance between transmitter and receiver and  λ 0 =c/f c  is the wavelength of the modelled propagation
```

### `EQ-0366` — Page 91

```
where  F rx,u, θ  and  F rx,u, ϕ  are the receive antenna element  u  field patterns in the direction of the spherical basis
```

### `EQ-0367` — Page 91

```
vectors,  θ ˆ    and  φ ˆ    respectively,  F tx,s, θ  and  F tx,s, ϕ  are the transmit antenna element  s  field patterns in the direction
```

### `EQ-0368` — Page 91

```
of the spherical basis vectors,  θ ˆ    and  φ ˆ    respectively. The delay (TOA) for ray  m  in cluster  n  for a link between
```

### `EQ-0369` — Page 92

```
vector  v    with speed  v , travel azimuth angle  ϕ v , elevation angle  θ v  and is given by
```

### `EQ-0370` — Page 92

```
In case of LOS,  the channel coefficient is calculated in the same way as in (8.4-27) except for n=1:
```

### `EQ-0371` — Page 92

```
where the corresponding delay (TOA) for cluster  n =1 for a link between Rx antenna  u  and Tx antenna  s  is
```

### `EQ-0372` — Page 92

```
OL n,m ( f ) =  α ( f )/1000 ·  c  ·
```

### `EQ-0373` — Page 92

```
α ( f ) is the frequency dependent oxygen loss per distance (dB/km) characterized in Subclause 7.6.1;
```

### `EQ-0374` — Page 92

```
τ    is the delay (s) obtained from Step 3 for deterministic clusters and from Step 5 for random clusters.
```

### `EQ-0375` — Page 92

```
way as given in Subclause 7.6.4; otherwise BL n,m ( f,t )=0dB for all  f  and  t .
```

---

## Tables Reference

| Table ID | Title | Page | Section |
|----------|-------|------|---------|
| 6.3-1 | Channel measurement capabilities | 14 | 802.11 ad/ay Channel Models: |
| 7.2-1 | Evaluation parameters for UMi-street canyon and UMa scenario | 21 | 802.11 ad/ay Channel Models: |
| 7.2-2 | Evaluation parameters for indoor-office scenarios | 21 | 802.11 ad/ay Channel Models: |
| 7.2-3 | Evaluation parameters for RMa | 22 | 802.11 ad/ay Channel Models: |
| 7.3-1 | Radiation power pattern of a single antenna element | 23 | 802.11 ad/ay Channel Models: |
| 7.4.1-1 | Pathloss models | 26 | 802.11 ad/ay Channel Models: |
| 7.4.3-1 | Material penetration losses | 30 | 802.11 ad/ay Channel Models: |
| 7.4.3-2 | O2I building penetration loss model | 30 | 802.11 ad/ay Channel Models: |
| 7.5-1 | Notations in the global coordinate system (GCS) | 33 | 802.11 ad/ay Channel Models: |
| 7.5-2 | Scaling factors for AOA, AOD generation | 35 | 802.11 ad/ay Channel Models: |
| 7.5-3 | Ray offset angles within a cluster, given for rms angle spre | 36 | 802.11 ad/ay Channel Models: |
| 7.5-4 | Scaling factors for ZOA, ZOD generation | 36 | 802.11 ad/ay Channel Models: |
| 7.5-5 | Sub-cluster information for intra cluster delay spread clust | 39 | 802.11 ad/ay Channel Models: |
| 7.5-7 | ZSD and ZOD offset parameters for UMa | 46 | 802.11 ad/ay Channel Models: |
| 7.5-8 | ZSD and ZOD offset parameters for UMi – Street Canyon | 46 | 802.11 ad/ay Channel Models: |
| 7.5-9 | ZSD and ZOD offset parameters for RMa | 46 | 802.11 ad/ay Channel Models: |
| 7.5-10 | ZSD and ZOD offset parameters for Indoor-Office | 46 | 802.11 ad/ay Channel Models: |
| 7.6.3.4-1 | Correlation type among TRPs | 55 | 7.5 can be optionally used. |
| 7.6.3.4-2 | Conditions when parameters are not spatially correlated. | 55 | 7.5 can be optionally used. |
| 7.6.4.1-1 | Self-blocking region parameters. | 57 | 7.5 can be optionally used. |
| 7.6.4.1-2 | Blocking region parameters. | 57 | 7.5 can be optionally used. |
| 7.6.4.1-3 | Description of signs | 58 | 7.5 can be optionally used. |
| 7.6.4.1-4 | Spatial correlation distance for different scenarios. | 59 | 7.5 can be optionally used. |
| 7.6.4.2-5 | Recommended blocker parameters | 59 | 7.5 can be optionally used. |
| 7.8-1 | Simulation assumptions for large scale calibration | 78 | 7.5 can be optionally used. |
| 7.8-2 | Simulation assumptions for full calibration | 79 | 7.5 can be optionally used. |
| 7.8-3 | Simulation assumptions for calibration for oxygen absorption | 80 | 38.900 V14.0.0 can be found in R1-170099 |
| 7.8-4 | Simulation assumptions for calibration for large bandwidth a | 80 | 38.900 V14.0.0 can be found in R1-170099 |
| 7.8-5 | Simulation assumptions for calibration for spatial consisten | 81 | 38.900 V14.0.0 can be found in R1-170099 |
| 7.8-6 | Simulation assumptions for calibration for blockage | 82 | 38.900 V14.0.0 can be found in R1-170099 |

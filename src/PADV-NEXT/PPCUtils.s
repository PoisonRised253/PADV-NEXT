.text
.global fres__Ff
fres__Ff:
    fres f1, f1
    blr

.global fabs__Ff
fabs__Ff:
    fabs f1, f1
    blr

.global fnabs__Ff
fnabs__Ff:
    fnabs f1, f1
    blr

.global FindMe__Fv
FindMe__Fv:
    mflr r3
    blr

.global getTB__Fv
getTB__Fv:
    mftbu r3
    mftb r4
    blr

"""Generate clearly labeled SYNTHETIC calibration data for software testing."""
from pathlib import Path
import numpy as np,pandas as pd
from calibrate import fit,predict

def synthetic():
    rng=np.random.default_rng(42);rows=[]
    for c in [0.,1.,2.,3.,4.,5.]:
        for _ in range(8):
            rows.append({"concentration":c,"corr0":round(1800*np.exp(-.17*c)+rng.normal(0,4)),
                         "corr30":round(80+100*c+rng.normal(0,3)),"corr90":round(40+120*c+rng.normal(0,3)),
                         "corr180":round(50+50*c+rng.normal(0,3)),"valid":1,"data_origin":"SYNTHETIC_DEMO"})
    return pd.DataFrame(rows)
if __name__=="__main__":
    out=Path("build");out.mkdir(exist_ok=True);df=synthetic();df.to_csv(out/"synthetic_standards.csv",index=False)
    model=fit(df,"synthetic concentration units")
    print("SYNTHETIC DEMO ONLY: leave-one-level-out MAE =",round(model["leave_one_level_out_mae"],4))
    print("No measured concentration performance is claimed.")

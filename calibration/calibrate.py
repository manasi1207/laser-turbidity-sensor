"""Fit a concentration calibration ONLY from user-supplied labeled standards."""
import argparse,json
from pathlib import Path
import numpy as np
import pandas as pd
from sklearn.linear_model import Ridge
from sklearn.metrics import mean_absolute_error
COLS=["corr0","corr30","corr90","corr180"]

def valid_rows(df):
    missing=set(COLS+["valid"])-set(df.columns)
    if missing:raise ValueError(f"Missing columns: {missing}")
    out=df.copy()
    for c in COLS+["valid"]:out[c]=pd.to_numeric(out[c],errors="coerce")
    mask=out["valid"].eq(1)&np.isfinite(out[COLS].to_numpy(float)).all(axis=1)&out["corr0"].gt(0)
    return out,mask

def features(df,blank):
    vals=df[COLS].to_numpy(float)
    b=np.asarray(blank,float)
    if b[0]<=0:raise ValueError("Blank inline channel must have positive corrected signal")
    inline=-np.log(np.maximum(vals[:,0],1)/b[0])
    scatter=(vals[:,1:]-b[1:])/b[0]
    return np.column_stack((inline,scatter))

def fit(df,unit="user-supplied concentration units"):
    df,mask=valid_rows(df)
    if "concentration" not in df:raise ValueError("Add measured concentration values to calibration CSV")
    df["concentration"]=pd.to_numeric(df["concentration"],errors="coerce")
    df=df.loc[mask&df["concentration"].notna()].copy()
    if (df.concentration<0).any():raise ValueError("Concentration must be nonnegative")
    blanks=df[df.concentration==0]
    if len(blanks)<3:raise ValueError("Need at least three valid measured zero-concentration blank samples")
    levels=sorted(df.loc[df.concentration>0,"concentration"].unique())
    if len(levels)<3:raise ValueError("Need three or more distinct nonzero measured standards")
    blank=blanks[COLS].median().to_numpy(float)
    x=features(df,blank);y=df.concentration.to_numpy(float)
    predictions=[]
    # Leave-one-concentration-level-out, not random row splits of repeat samples.
    # Endpoint folds are extrapolation stress checks; errors are reported honestly.
    for level in levels:
        held=(y==level);m=Ridge(alpha=0.0001).fit(x[~held],y[~held])
        predictions.extend(zip(y[held].tolist(),m.predict(x[held]).tolist()))
    model=Ridge(alpha=0.0001).fit(x,y)
    return {"unit":unit,"blank":blank.tolist(),"coefficients":model.coef_.tolist(),"intercept":float(model.intercept_),
            "feature_min":x.min(axis=0).tolist(),"feature_max":x.max(axis=0).tolist(),
            "max_concentration":float(y.max()),"calibration_rows":len(df),
            "nonzero_levels":[float(v) for v in levels],
            "leave_one_level_out_mae":float(mean_absolute_error(*zip(*predictions)))}

def predict(df,model):
    out,mask=valid_rows(df)
    result=out.copy(); result["estimate"]=np.nan;result["status"]="invalid_sensor_reading"
    if not mask.any():return result
    x=features(out.loc[mask],model["blank"])
    lo,hi=np.asarray(model["feature_min"]),np.asarray(model["feature_max"])
    tolerance=np.maximum(.02*(hi-lo),.001)
    inside=((x>=lo-tolerance)&(x<=hi+tolerance)).all(axis=1)
    est=x@np.asarray(model["coefficients"])+model["intercept"]
    within=(est>=-.05*model["max_concentration"])&(est<=1.05*model["max_concentration"])
    ix=out.index[mask]
    result.loc[ix,"status"]=np.where(inside&within,"calibrated_estimate","outside_calibration")
    allowed=ix[inside&within]
    result.loc[allowed,"estimate"]=np.clip(est[inside&within],0,model["max_concentration"])
    return result

def main():
    p=argparse.ArgumentParser();s=p.add_subparsers(dest="cmd",required=True)
    fitp=s.add_parser("fit");fitp.add_argument("csv");fitp.add_argument("--unit",required=True);fitp.add_argument("--model",default="build/calibration.json")
    pred=s.add_parser("predict");pred.add_argument("csv");pred.add_argument("--model",default="build/calibration.json");pred.add_argument("--output",default="build/predictions.csv")
    a=p.parse_args();df=pd.read_csv(a.csv,comment="#")
    if a.cmd=="fit":
        result=fit(df,a.unit);path=Path(a.model);path.parent.mkdir(parents=True,exist_ok=True);path.write_text(json.dumps(result,indent=2)+"\n");print(json.dumps(result,indent=2))
    else:
        model=json.loads(Path(a.model).read_text());output=Path(a.output);output.parent.mkdir(parents=True,exist_ok=True);predict(df,model).to_csv(output,index=False);print(f"Saved {output}")
if __name__=="__main__":main()

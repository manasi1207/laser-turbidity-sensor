import pandas as pd
import pytest
from calibrate import fit,predict
from demo import synthetic
def test_synthetic_demo():
    df=synthetic();m=fit(df,"synthetic units")
    results=predict(df,m)
    assert m["leave_one_level_out_mae"]<.15
    assert (results.status=="calibrated_estimate").sum()>40
def test_reject_outside():
    df=synthetic();m=fit(df,"synthetic units")
    rows=pd.DataFrame([{"corr0":50,"corr30":2000,"corr90":2000,"corr180":2000,"valid":1},
                       {"corr0":1500,"corr30":120,"corr90":100,"corr180":60,"valid":0}])
    res=predict(rows,m)
    assert list(res.status)==["outside_calibration","invalid_sensor_reading"]
    assert res.estimate.isna().all()
def test_requires_blanks():
    df=synthetic()
    with pytest.raises(ValueError,match="blank"):fit(df[df.concentration>0])

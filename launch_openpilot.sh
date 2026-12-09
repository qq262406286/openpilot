#!/usr/bin/env bash
export ATHENA_HOST='ws://athena.mr-one.cn'
export API_HOST='http://res.mr-one.cn'
# Skip onboarding on startup
echo -n "2" > /data/params/d/HasAcceptedTerms
echo -n "1.0" > /data/params/d/HasAcceptedTermsSP
echo -n "0.2.0" > /data/params/d/CompletedTrainingVersion
echo -n "0" > /data/params/d/IsMetric




# Force device timezone to America/Los_Angeles
sudo ln -sf /usr/share/zoneinfo/America/Los_Angeles /data/etc/localtime
sudo sh -c 'echo America/Los_Angeles > /data/etc/timezone'
export TZ="America/Los_Angeles"
exec ./launch_chffrplus.sh

using ParameterInfo.RebalancingOracleDescriptions;

namespace Controler
{
    public class FixedIntervalRebalancing : IRebalancingStrategy
    {
        public int Period { get; private set; }

        public FixedIntervalRebalancing(int period)
        {
            Period = period;
        }

        public bool IsRebalancingTime(int time)
        {
            return time % Period == 0;
        }
    }
}
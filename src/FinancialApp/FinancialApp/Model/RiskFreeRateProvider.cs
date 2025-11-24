using ParameterInfo;
using System;
using TimeHandler;

namespace Model
{
    public class RiskFreeRateProvider
    {
        public double RiskFreeRate { get; set; }

        public RiskFreeRateProvider(double riskFreeRate)
        {
            RiskFreeRate = riskFreeRate;
        }


        public double GetRiskFreeRateAccruedValue(DateTime startDate, DateTime endDate)
        {
            if (endDate < startDate)
                throw new ArgumentException("La date de fin doit être postérieure à la date de début.");

            double time = (endDate - startDate).TotalDays;
            time = time / 365.0;

            double accruedValue = Math.Exp(RiskFreeRate * time);

            return accruedValue;
        }
    }
}
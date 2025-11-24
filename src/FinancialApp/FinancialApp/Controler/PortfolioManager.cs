using Model;
using MarketData;

namespace Controler
{
    public class PortfolioManager
    {
        private Portfolio portfolio;

        public PortfolioManager(Portfolio portfolio_)
        {
            this.portfolio = portfolio_;
        }

        public void UpdatePortfolio(double[] compo, DataFeed dataFeed, RiskFreeRateProvider riskFreeRate)
        {
            portfolio.UpdatePortfolio(compo, dataFeed, riskFreeRate);
        }

        public double GetPortfolioValue(DataFeed dataFeed, RiskFreeRateProvider riskFreeRate)
        {
            return portfolio.GetPortfolioValue(dataFeed, riskFreeRate);
        }
    }
}
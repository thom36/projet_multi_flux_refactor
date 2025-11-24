namespace Controler
{
    public interface IRebalancingStrategy
    {
        bool IsRebalancingTime(int time);
    }
}
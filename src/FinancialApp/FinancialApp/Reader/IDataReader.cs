using System;

namespace Reader
{
    public interface IDataReader<T>
    {
        T LoadData(string filePath);
    }
}
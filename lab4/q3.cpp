#include<iostream>
#include<vector>
using namespace std;

int mergeAndCount(vector<int>& arr,int left,int mid,int right)
{
	vector<int> leftArr(arr.begin()+left,arr.begin()+mid+1);
	vector<int> rightArr(arr.begin()+mid+1,arr.begin()+right+1);

	int i=0,j=0,k=left,inversions=0;

	while(i<leftArr.size() && j<rightArr.size())
	{
		if(leftArr[i]<=rightArr[j])
		{
			arr[k++]=leftArr[i++];
		}
		else
		{
			arr[k++]=rightArr[j++];
			inversions+=leftArr.size()-i;
		}
	}
	while(i<leftArr.size())
	{
		arr[k++]=leftArr[i++];
	}
	while(j<rightArr.size())
	{
		arr[k++]=rightArr[j++];
	}

	return inversions;
}

int mergeSortAndCount(vector<int>& arr,int left,int right)
{
	if(left>=right) return 0;

	int mid=(left+right)/2;
	int invCount=0;

	invCount+=mergeSortAndCount(arr,left,mid);
	invCount+=mergeSortAndCount(arr,mid+1,right);
	invCount+=mergeAndCount(arr,left,mid,right);

	return invCount;
}

int invert(vector<int>& Ranks,vector<int>& FinalRanks,int n)
{
	vector<int> transformed(n);
	for(int i=0;i<n;i++)
	{
		for(int j=0;j<n;j++)
		{
			if(FinalRanks[i]==Ranks[j])
			{
				transformed[i]=j;
				break;
			}
		}
	}
	return mergeSortAndCount(transformed,0,n-1);
}

int main()
{
	int n;
	cout<<"Enter ranks size: ";
	cin>>n;

	cout<<"Enter prelim ranks:"<<endl;
	vector<int> Ranks(n);
	for(int i=0;i<n;i++)
	{
		cin>>Ranks[i];
	}	

	cout<<"Prelim ranks: "<<endl;
	for(int num : Ranks)
	{
		cout<<num<<" ";
	}
	cout<<endl<<endl;

	cout<<"Enter final ranks:"<<endl;
	vector<int> FinalRanks(n);
	for(int i=0;i<n;i++)
	{
		cin>>FinalRanks[i];
	}	

	cout<<"Final ranks: "<<endl;
	for(int num : FinalRanks)
	{
		cout<<num<<" ";
	}
	cout<<endl;

	int inversions=invert(Ranks,FinalRanks,n);
	cout<<"\nNumber of Ranking Inversions: "<<inversions<<endl;
}

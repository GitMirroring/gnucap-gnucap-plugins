extern "C" {
#include <suitesparse/umfpack.h>
}

#include "io_trace.h"

struct UmfpackError : public std::exception {
  UmfpackError( const int& e )
    : e_( e )
  {}

  const char* what() const noexcept override
  { untested();
    switch( e_ )
      { untested();
      case UMFPACK_OK:
	return "UMFPACK was successful";
      case UMFPACK_WARNING_singular_matrix:
	return "Matrix is singular. There are exact zeros on the diagonal of U";
      case UMFPACK_WARNING_determinant_underflow:
	return "The determinant is nonzero, but smaller in magnitude than the smallest positive floating-point number.";


      case UMFPACK_ERROR_n_nonpositive:
      case UMFPACK_ERROR_out_of_memory:
	return "\
Insufficient memory to perform the symbolic analysis. If the \
analysis requires more than 2GB of memory and you are using \
the 32-bit (\"int\") version of UMFPACK, then you are guaranteed \
to run out of memory. Try using the 64-bit version of UMFPACK.";
      case UMFPACK_ERROR_argument_missing:
	return "One or more required arguments is missing.";
      case UMFPACK_ERROR_internal_error:
	return "\
Something very serious went wrong. This is a bug. \
Please contact the author (davis@cise.ufl.edu).";
      default:
	std::stringstream ss;
	ss << "unknown error: " << e_;
	return ss.str().c_str();
      }
  }
private:
  const int e_;
};

struct UmfpackMatrixHolder {
  UmfpackMatrixHolder( const int n_ = 0 )
    : n(n_), nz(0), _Ap( n_+1, 0 )
  { untested();
  }

  void clear() { untested();
    n = 0;
    nz = 0;
    _Ap.clear();
    _Ai.clear();
    _Ax.clear();
  }

  template< class Vector >
  void call( const Vector& in, Vector& out ) const {  untested();
    assert(false);
    assert( in.size() == n );
    assert( out.size() == n );

    // clear out
    for( int i = 0; i < n; ++i )
      out[ i ] = 0;

	 for( int i = 0; i < n; ++i )
	 { untested();
		 for( int j = _Ap.at( i ); j < _Ap[i+1]; ++j )
		 { untested();
			 out[ _Ai.at( j ) ] += _Ax.at( j ) * in.at( i );
		 }
	 }
  }


  int n;
  int nz;

  std::vector<int> _Ap; //colptr
  std::vector<int> _Ai; //row ind
  std::vector<double> _Ax;  //value.d

  int const* Apdata(){ return _Ap.data(); }
  int const* Aidata(){ return _Ai.data(); }
  double const* Axdata(){ return _Ax.data(); }

}; // UmfpackMatrixHolder


typedef std::vector<double> Vector;

class UmfpackMatrix {
	typedef std::pair< unsigned int, double > ColValPairType;
	typedef std::vector< ColValPairType > RowType;
	typedef std::vector< RowType > DataType;

public:
	UmfpackMatrix( const unsigned int n )
		: data_( n ), n_( n ), e_(0)
	{}

	void add_transpose( unsigned col, unsigned row, const double val ) { itested();
		RowType& coldata = data_.at( col );
		ColValPairType p( row, val );

		for( auto& r : coldata ) { itested();
			if( r.first == p.first ) { untested();
				r.second += p.second;
				return;
			}else{ untested();
			}
		}

		// not found
		++e_;
		coldata.push_back( p );
	}

	double get( const unsigned int rowIdx, const unsigned int colIdx ) const
	{ untested();
		const RowType& row = data_.at( rowIdx );

		for( const auto& r : row )
		{ untested();
			if( r.first == colIdx )
			{ untested();
				return r.second;
			}
		}

		return 0;
	}

	void clear()
	{ untested();
		for( auto& row : data_ )
		{ untested();
			row.clear();
		}
	}

	void print( std::ostream& s ) const
	{ untested();
		s << "***** MAYBE THIS IS THE TRANSPOSE *****" << std::endl;

		for( auto row : data_ )
		{ untested();
			if( row.empty() )
				std::cout << "[empty row]";

			// first sort each row
			std::sort( row.begin(), row.end() );

			for( auto p : row )
				s << " ( " << p.first << ", " << p.second << " )";
			s << std::endl;
		}
	}

	void matrix( UmfpackMatrixHolder& m ) const { untested();
		m.clear();

		m.n = n_;

		int rowStartIdx = 0;
		m._Ap.push_back( rowStartIdx );
		for( auto row : data_ ) { untested();
			std::sort( row.begin(), row.end() );

			// add data to matrix holder
			for( const ColValPairType& pair : row ) { untested();
				m._Ai.push_back( pair.first );
				m._Ax.push_back( pair.second );
				rowStartIdx++;
				m.nz++;
			}

			// add end of row counter
			m._Ap.push_back( rowStartIdx );
		}
	}

	unsigned int n() const { return n_; }
	unsigned int e() const { return e_; }
	unsigned int cols() const { return n_; }
	unsigned int rows() const { return n_; }

private:
	DataType data_;
	const unsigned int n_;
	unsigned int e_;
}; // UmfpackMatrix

namespace detail{

void clear(double*){ untested(); }
double* data(double*x){ untested(); return x;}
double const* data(double const*x){  untested();return x;}

void clear(std::vector<double> x){ x.clear(); }
double* data(std::vector<double>& x){ return x.data();}
double const* data(std::vector<double> const& x){ return x.data();}

// BUG: inefficient
class UMF_LU{
public:
	UMF_LU(UMF_LU&& o)
		: Numeric(std::move(o.Numeric)), _m(std::move(o._m))
		  // 	_control(o._control), _info(o._info) whatever.
	{ untested();
		o.Numeric=NULL;
		umfpack_di_defaults(_control);
		//  _control[UMFPACK_IRSTEP]=20;
		//_control[UMFPACK_PRL]=4;
	}
	UMF_LU() : Numeric(NULL) { untested();
		umfpack_di_defaults(_control);
		//  _control[UMFPACK_IRSTEP]=20;
		//   _control[UMFPACK_PRL]=4;
	}
	template<class M>
	UMF_LU(M const& A){ untested();

		// get matrix data
		A.matrix(_m);
		trace1("got matrix", _m.n);

		// helper variables
		int status;
		void *Symbolic;

		// set defaults
		// umfpack_di_defaults(_control);

		assert(_m._Ap.size());
		assert(_m._Ai.size());
		assert(_m._Ax.size());
		// symbolic factorisation
		error(bTRACE, "performing symbolic LU %d\n", _m.n);
		_control[UMFPACK_ORDERING] = UMFPACK_ORDERING_BEST;
		status = umfpack_di_symbolic ( _m.n, _m.n, _m.Apdata(),
				_m.Aidata(), _m.Axdata(),
				&Symbolic, _control, _info) ;
		if( status != UMFPACK_OK ){ untested();
			umfpack_di_free_symbolic (&Symbolic) ;
			throw UmfpackError( status );
		}else{ untested();
		}

		// numeric factorisation
		trace1("numerical fact", _m.n);
		error(bTRACE, "performing numerical LU %d\n", _m.n);
		error(bTRACE, "sizes: %d %d %d\n", _m._Ap.size(), _m._Ai.size(), _m._Ax.size());
		status = umfpack_di_numeric ( _m.Apdata(), _m.Aidata(), _m.Axdata(),
				Symbolic, &Numeric, _control, _info) ;
		error(bTRACE, "done numerical LU %d\n", _m.n);

		// free symbolic factorisation
		umfpack_di_free_symbolic (&Symbolic) ;

		if( status != UMFPACK_OK ){ untested();
			throw UmfpackError( status );
		}else{ untested();
		}


	}
public: //assign
	UMF_LU& operator=(UMF_LU&& o)
		// 	_control(o._control), _info(o._info) whatever.
	{ itested();
		Numeric = std::move(o.Numeric);
		_m = std::move(o._m);
		o.Numeric = NULL;
		return *this;
	}

	template<class Vector_>
	void backsubst(Vector_&x, const Vector_& b){ untested();
//		error(bTRACE, "backsubst %d\n", b.size());
//		assert( b.size() == unsigned(_m.n) );
//		assert( x.size() == unsigned(_m.n) );

		clear(x);

		int status = umfpack_di_solve (UMFPACK_A, _m.Apdata(),
				_m.Aidata(), _m.Axdata(),
				data(x), data(b), Numeric, _control, _info) ;

#ifdef DEBUG_
		std::cout << "IRSTEPS " << _info[UMFPACK_IR_TAKEN] << "\n";
#endif

		if( status != UMFPACK_OK ){ untested();
			throw UmfpackError( status );
		}else{ untested();
		}
	}

	~UMF_LU(){ untested();
		umfpack_di_free_numeric(&Numeric);
	}

private:
	void* Numeric;
	UmfpackMatrixHolder _m;
	double _control [UMFPACK_CONTROL];
	double _info[UMFPACK_INFO];
}; // UMF_LU

} // detail

template<class Matrix, class Vector >
void umfpackSolve( const Matrix& A, Vector&x, const Vector& b )
{ untested();

	detail::UMF_LU lu(A);
	lu.backsubst(x, b);
}
